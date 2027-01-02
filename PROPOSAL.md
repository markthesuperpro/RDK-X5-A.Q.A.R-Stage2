# A.Q.A.R-Autonomous-Quadruped-Monitoring-Robot — Stage 3 Project Proposal

A quadruped assiting robot, made for monitoring elders, powered mainly by RDK X5, RaspberryPi Zero 2W and ESP32. Compactly fitted with LiDAR for Navigation, RaspberryCam for Fall-down Detection.


| Field | Details |
|---|---|
| **Participant** | Mark |
| **Hardware** | D-Robotics RDK X5 |
| **Controller** | ESP32, ESP32-C3 |
| **Software** | ROS 2 / TROS / ESP32 Firmware |
| **Status** | Stage 3 |
| **Repository** | https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3 |
| **Roadmap** | [ROADMAP.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ROADMAP.md) |
| **Proposal Version:** | 2.0 |
| **Last Updated** | 29-11-2026 |

## 1. Summary

In many households, eldery require consistent care and monitoring for their safety. However, not everyone have all the time to care for their eldery. That is why we created a quadruped walking robot that can monitors your elders for you in real-time. The robot is powered by RDKx5 and ESP32 as the motor driver. In current status, it is fully able to navigates to mult-waypoints and has built-in, multi-person falldown detection for eldery with LINE Message API (Image include).

## 2. Problem & Intended Use

- **Problem:** Many households have issues with the lack of time to care for their eldery
- **Target User:** People who need help in monitoring eldery
- **Operating Environment:** Indoor
- **Objective:** Monitors and assists eldery

## 3. Proposed Solution

The quadruped robot is fitted with MS200 Lidar, in which its data is used for navigation and localization. A camera is also attached to the robot to be able to monitor the eldery current status. Next, the RDK X5 will run a custom program using each of the nodes data (Eg. /scan, MJPEG streams -> Model -> AI node, etc) and calculate its decision logically. For example, if the robot camera detects an eldery on the floor, it would stop its navigation and send LINE noticiations to all known users. Finally, the robot will publish data to the ESP32 node as movement commands. 

## 4. Human-Robot Interaction

1. User starts the robot
2. robot initializes it Micro ROS Agent connection
3. robot established connections with RDK X5 via publisher and subscriber nodes
5. RDK X5 recieves and starts its navigation computation and fall-down detection
6. RDK X5 sent movement commands
7. Robot recieves commands and executes tasks

## 5. Implementation Status

| Status | Component | Description / Evidence |
|---|---|---|
| Done | ESP32 & Servo motors | ESP32 is able to recieve ROS2 commands and send servo motors signals for movements. |
| Done | RDK X5 | Able to communicate directly with components |
| Done | Raspberry Pi Camera | Publish Camera Data as stream |
| Done | Lidar | publish /Laser_scan data to RDK X5 for mapping environment |

## 6. System Overview

**High-Level Data Flow**

```mermaid
flowchart LR

    %% =========================================================
    %% A. ROBOT-SIDE HARDWARE
    %% =========================================================
    subgraph ROBOT["A.Q.A.R — Robot-Side Hardware"]
        direction TB

        subgraph LIDAR_HW["LiDAR Input"]
            direction TB
            MS200["MS200 LiDAR"]
            ESP32C3["ESP32-C3<br/>MS200 Serial Acquisition<br/>micro-ROS Client"]

            MS200 -->|"UART serial data"| ESP32C3
        end

        subgraph CAMERA_HW["Camera Input"]
            direction TB
            PI_CAM["Raspberry Pi AI Camera"]
            PI_ZERO["Raspberry Pi Zero 2 W<br/>rpicam-mjpeg-http Server"]

            PI_CAM -->|"Camera Interface"| PI_ZERO
        end

        MANUAL_INPUT["Manual Command Source<br/>Terminal / Optional Joystick"]
    end

    %% =========================================================
    %% B. RDK X5 — HIGH-LEVEL COMPUTATION
    %% =========================================================
    subgraph RDK["D-Robotics RDK X5 — TROS Humble / ROS 2"]

        %% -----------------------------------------------------
        %% B1. CPU — ROS 2, NAVIGATION AND ORCHESTRATION
        %% -----------------------------------------------------
        subgraph CPU["RDK X5 CPU — ROS 2 Nodes & System Orchestration"]
            direction TB

            %% LiDAR ingestion and odometry
            subgraph LIDAR_PIPE["1. LiDAR Ingestion & Motion Estimation"]
                direction LR

                AGENT_L["Micro-ROS Agent<br/>LiDAR UDP Port"]

                SCAN["/scan<br/>sensor_msgs/msg/LaserScan"]

                STAMP["topic_tools transform<br/>RDK X5 Timestamping"]

                SCAN_STAMPED["/scan_stamped<br/>sensor_msgs/msg/LaserScan"]

                RF2O["RF2O Laser Odometry<br/>Scan Matching"]

                ODOM["/odom<br/>nav_msgs/msg/Odometry"]

                TF_ODOM["/tf<br/>odom → base_footprint"]

                URDF["quadbot/description/<br/>robot.urdf"]

                RSP["robot_state_publisher"]

                TF_ROBOT["/tf_static<br/>base_footprint → base_link<br/>base_link → laser_frame"]

                AGENT_L --> SCAN
                SCAN --> STAMP --> SCAN_STAMPED
                SCAN_STAMPED --> RF2O
                RF2O --> ODOM
                RF2O -.->|"Dynamic transform"| TF_ODOM
                URDF --> RSP
                RSP -.->|"Fixed transforms"| TF_ROBOT
            end

            %% Map creation
            subgraph MAPPING["2. Mapping — Map Creation"]
                direction LR

                SLAM["SLAM Toolbox<br/>Online Mapping"]

                MAP["/map<br/>nav_msgs/msg/OccupancyGrid"]

                MAP_SAVER["nav2_map_server<br/>map_saver_cli"]

                MAP_FILE["Saved Map<br/>rdk_x5.yaml + rdk_x5.png"]

                SLAM --> MAP --> MAP_SAVER --> MAP_FILE
            end

            %% Autonomous navigation
            subgraph NAV["3. Autonomous Navigation — EasyNav"]
                direction TB

                MAP_MANAGER["EasyNav Maps Manager<br/>Loads Saved Costmap"]

                SENSORS["EasyNav Sensors Node<br/>LaserScan: /scan_stamped"]

                EASY["EasyNav System<br/>MHAMCL Localizer<br/>Costmap Planner<br/>RPP Controller<br/>Diagnostic Recovery"]

                %% Interactive goal input
                RVIZ["RViz2<br/>2D Goal Pose"]

                GOAL_TOPIC["/goal_pose<br/>geometry_msgs/msg/PoseStamped"]

                %% Multi-waypoint navigation
                PATROL["patrolling_node.py<br/>Nav2 Simple Commander"]

                ACTION["NavigateToPose<br/>Action"]

                BRIDGE["easynav_nav2_bridge<br/>Nav2Bridge / GoalManagerClient"]

                MAP_FILE --> MAP_MANAGER
                MAP_MANAGER --> EASY
                SENSORS --> EASY

                RVIZ --> GOAL_TOPIC --> EASY

                PATROL --> ACTION --> BRIDGE --> EASY
            end

            %% Motion command conversion
            subgraph MOTION["4. Motion Command Conversion & Transport"]
                direction LR

                CMD_VEL["/cmd_vel<br/>geometry_msgs/msg/Twist"]

                VEL2TXT["vel2txt.py<br/>Raw Twist → FORWARD / LEFT / RIGHT<br/>Availability-Gated Forwarding"]

                AVAIL["/esp32/availability<br/>std_msgs/msg/Bool<br/>Shared AI + ESP32 Publishers"]

                CMD_STR["/cmd_str<br/>std_msgs/msg/String"]

                MANUAL_PUB["Manual ROS 2 String Publisher<br/>FORWARD / BACKWARD / LEFT / RIGHT"]

                AGENT_M["Micro-ROS Agent<br/>Motion UDP Port"]

                EASY --> CMD_VEL --> VEL2TXT
                AVAIL -->|"Command availability gate"| VEL2TXT
                VEL2TXT --> CMD_STR
                MANUAL_PUB --> CMD_STR
                CMD_STR --> AGENT_M
            end

            %% Human monitoring — CPU-side processing
            subgraph PERCEPTION["5. Human Monitoring — CPU Processing"]
                direction LR

                MJPEG["HTTP MJPEG Stream<br/>Wi-Fi"]

                CAPTURE["Python AI_Node<br/>ThreadedVideoCapture"]

                FALL["Fall-State Detection<br/>Pose Keypoints & Threshold Logic"]

                MJPEG --> CAPTURE
                FALL --> AVAIL
            end
        end

        %% -----------------------------------------------------
        %% B2. BPU — HARDWARE-ACCELERATED AI INFERENCE
        %% -----------------------------------------------------
        subgraph BPU["RDK X5 BPU — AI Acceleration"]
            direction TB

            YOLO["YOLOv8m Pose<br/>BPU Inference — Core 0"]
        end
    end

    %% =========================================================
    %% C. LOW-LEVEL MOTOR CONTROL
    %% =========================================================
    subgraph ACTUATION["ESP32 — Low-Level Motion Control"]
        direction TB

        ESP32["ESP32 DEVKIT<br/>Micro-ROS Client<br/>Gait & Inverse-Kinematics Firmware"]

        SERVOS["12 Servo Motors<br/>Quadruped Locomotion"]

        ESP32 -->|"Servo signals"| SERVOS
    end

    %% =========================================================
    %% D. EXTERNAL NOTIFICATION
    %% =========================================================
    subgraph NOTIFICATION["External Notification Service"]
        direction TB

        LINE["LINE Messaging API<br/>Push Notifications"]
    end

    %% =========================================================
    %% E. INTER-SYSTEM CONNECTIONS
    %% =========================================================

    %% LiDAR: ESP32-C3 → RDK X5
    ESP32C3 -->|"Wi-Fi / micro-ROS UDP"| AGENT_L

    %% TF and odometry consumed by mapping and navigation
    TF_ODOM --> EASY
    TF_ROBOT --> SENSORS

    %% SLAM uses the estimated robot transform
    TF_ODOM -.-> SLAM
    TF_ROBOT -.-> SLAM

    %% Laser scan is consumed by mapping and localization
    SCAN_STAMPED --> SLAM
    SCAN_STAMPED --> SENSORS

    %% Camera: Raspberry Pi → RDK X5
    PI_ZERO -->|"HTTP MJPEG over Wi-Fi"| MJPEG

    %% CPU ↔ BPU inference
    CAPTURE -->|"Image frames"| YOLO
    YOLO -->|"Pose keypoints"| FALL

    %% AI event notification
    FALL -->|"Persistent fall alert / HTTPS"| LINE

    %% Manual command input
    MANUAL_INPUT --> MANUAL_PUB

    %% ESP32 motion control communication
    AGENT_M -->|"micro-ROS UDP commands"| ESP32

    %% ESP32 availability feedback
    ESP32 -->|"Availability Bool"| AGENT_M
    AGENT_M -->|"ROS 2 availability topic"| AVAIL

    %% =========================================================
    %% F. VISUAL STYLING
    %% =========================================================

    classDef sensor fill:#dbeafe,stroke:#2563eb,color:#172554,stroke-width:1.5px
    classDef hardware fill:#f1f5f9,stroke:#64748b,color:#1e293b,stroke-width:1.5px
    classDef compute fill:#ede9fe,stroke:#7c3aed,color:#2e1065,stroke-width:1.5px
    classDef topic fill:#f3e8ff,stroke:#9333ea,color:#3b0764,stroke-width:1.5px
    classDef control fill:#ffedd5,stroke:#ea580c,color:#431407,stroke-width:1.5px
    classDef safety fill:#fee2e2,stroke:#dc2626,color:#7f1d1d,stroke-width:2px
    classDef output fill:#dcfce7,stroke:#16a34a,color:#14532d,stroke-width:1.5px
    classDef artifact fill:#fef3c7,stroke:#d97706,color:#78350f,stroke-width:1.5px

    class MS200,PI_CAM,MANUAL_INPUT sensor
    class ESP32C3,PI_ZERO,ESP32 hardware
    class AGENT_L,STAMP,RF2O,URDF,RSP,SLAM,MAP_SAVER,MAP_MANAGER,SENSORS,EASY,RVIZ,PATROL,BRIDGE,VEL2TXT,MANUAL_PUB,AGENT_M,CAPTURE,FALL compute
    class SCAN,SCAN_STAMPED,ODOM,TF_ODOM,TF_ROBOT,MAP,GOAL_TOPIC,CMD_VEL,CMD_STR topic
    class AVAIL safety
    class YOLO control
    class MAP_FILE artifact
    class SERVOS,LINE output

    style ROBOT fill:#f8fafc,stroke:#94a3b8,stroke-width:2px
    style RDK fill:#faf5ff,stroke:#7c3aed,stroke-width:2px
    style CPU fill:#eff6ff,stroke:#60a5fa,stroke-width:1.5px
    style BPU fill:#f5f0ff,stroke:#a78bfa,stroke-width:1.5px
    style ACTUATION fill:#fff7ed,stroke:#ea580c,stroke-width:2px
    style NOTIFICATION fill:#f0fdf4,stroke:#16a34a,stroke-width:1.5px
```

**Compute Allocation**

| Hardware | Responsibility |
|---|---|
| RDK X5 CPU | ROS 2 integration, navigation |
| RDK X5 BPU | AI inference |
| ESP32 | Motor Control |
| ESP32-C3 | Lidar Data Relay |
| RapberryPi Camera | Publish Real-time Camera Stream for RDK X5 |

## 7. Objectives & Success Criteria

| Objective | Success Criteria | Verification |
|---|---|---|
| Sensor integration | 40-50 FPS | Logs / Visualization |
| Mapping | 40-60% accurancy | Map / Recorded runs |
| Navigation | Able to navigate accross different room enviroments | Repeated navigation tests |
| AI inference | 10-20 FPS (in success in spotting human) | BPU benchmarks |

## 8. Scope & Priorities

| Priority | Capability | Expected Result |
|---|---|---|
| Must | Motor Control | FORWARD,BACKWARD,LEFT,RIGHT |
| Must | Map Navigation | Create map, follow map |
| Should | Detect human via camera | Use AI interface and detect human |

## 9. Hardware & Software Requirements

**Hardware:**
| Component | Qty. | Model / Interface | Purpose |
|---|---:|---|---|
| RDK X5 | 1 | RDK OS, TROS | Main computing platform |
| ESP32 | 1 | ESP 32 DEV | Low-level motor controller |
| ESP32-C3 | 1 | ESP 32-C3 Super mini | Low-level LiDAR Data Relay |
| RaspberryPi Camera | 1 | - | Visual perception for Fall-down Detection |
| Lidar | 1 | MS200 LiDAR | LiDAR for navigation and localization |
| Servo Motors | 4 legs x 3 motors + x2 Yaw/Tilt Camera Servos | Mini-servo | Locomotion |

**Software Stack:** <ROS 2 distribution, TROS version, SLAM framework, Nav2, AI runtime, firmware and other important dependencies.>
| Component | Version | Purpose |
|---|---|---|
| TROS / ROS 2 | Humble | ROS system |
| SLAM | LATEST-Humble | Mapping |
| EasyNav | Humble | Navigation, Localization, Path Planning, etc |

## 10. Development Roadmap

| Milestone | Planned Work | Completion Evidence |
|---|---|---|
| 1. Integration | Robot Hardware (e.g. Servos) | Visual Movements |
| 2. Perception | Sensor and Camera processing | sensor outputs logs |
| 3. Autonomous Navigation | SLAM and EasyNav Firmware | Successful navigation tests |
| 4. Optimization | BPU inference and performance | Benchmarks Screenshots |
| 5. Final Demonstration | Checking and Integration | Public demonstration - E.g. Video, Docs, etc. |


## 11. Definition of Done

Robot musts can:
 - Autonomous Movements
 - Real-time detection
 - Demonstate navigation capabilities
 - Shows monitoring effectiveness

# Requirements Traceability

| Official Stage 2 requirement | Supporting deliverable |
|---|---|
| Operating scenario and constraints | [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/PROPOSAL.md) |
| Intended users and interaction | [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/PROPOSAL.md) |
| Core AI capabilities and innovation | [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/PROPOSAL.md) |
| Architecture and data flow | [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ARCHITECTURE.md) |
| Module responsibilities and failure modes | [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ARCHITECTURE.md) |
| BPU / CPU | [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ARCHITECTURE.md) |
| ROS 2 graph and interfaces | Architecture diagrams |
| BOM and engineering timeline | [ENGINEERING_PLAN.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/docs/ENGINEERING_PLAN.md) / [ROADMAP.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ROADMAP.md) |
| risks and mitigation | [ENGINEERING_PLAN.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/docs/ENGINEERING_PLAN.md) |
| Repository structure | [GitHub](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3) |
| Community post | [Discord](https://discord.com/channels/1300358874280230994/1503706103752429618/threads/1565947368782831757) |

## References & Evidence

- **Development Roadmap:** [ROADMAP.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ROADMAP.md)
- **Demonstration:** [VIDEO](https://youtu.be/aV60QgwEVpk)
- **Technical Evidence:** [Evidence](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/tree/main/evidence)
- **RDK repo:** [Official Robotics Dream Keeper Challenge — Stage 2](https://github.com/D-Robotics/Robotics-Dream-Keeper-Challenge-Winter)
- **RDK Documention:** [RDK X5 documentation](https://developer.d-robotics.cc/)
