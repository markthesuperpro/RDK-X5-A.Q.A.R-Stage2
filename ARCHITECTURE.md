# Architecture

> **Status:** Stage 3 — Finished
> **Related:** [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/PROPOSAL.md) · [README.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/README.md)

## 1. System Flow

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

The RDK X5 handles perception and navigation and mapping, while the ESP32 and ESP32-C3 handles low-level locomotion and hardware control. RaspberryPi Camera handles Camera Stream.

The execution flow is:

1. **Sensing:** LiDAR collects data from surrounding environments and ESP32-C3 publishes the Data. RaspberryPi camera streams image stream.
2. **Processing:** RDK X5 receives sensor data and performs Navigation and Fall-down Detection calculations.
3. **Navigation:** SLAM provides maps, while EasyNav Firmware calculates navigations.
4. **Actuation:** The ESP32 translates high-level ROS2 movement commands into quadruped locomotion.

## 2. Components & Responsibilities

| Component | Runs on | Responsibility | Interfaces |
|---|---|---|---|
| ESP32 Firmware | ESP32 | Motor control and sensor detection | Hardware I/O, ROS2 command protocol |
| ESP32 Bridge | RDK X5 | Connects to ESP32 hardware with ROS 2 | Wi-Fi, ROS 2 |
| RaspberryPi Camera Package | RaspberryPi Camera | Streams Camera Streams to RDK X5 | Image stream |
| SLAM | RDK X5 | Builds the map | `/map`, TF |
| EasyNav Firmware | RDK X5 | controls autonomous navigation | Map, `/cmd_vel` |
| MS200 LiDAR | ESP32-C3 super mini | Sends sensory data to the main RDK X5 | `/scan` |
| Motor Controller | ESP32 | Converts movement commands into leg movements | Movement command packets |

## 3. ROS 2 Interfaces

### Topics

| Topic | Message Type | Publisher → Subscriber | Purpose |
|---|---|---|---|
| `/scan` | `sensor_msgs/msg/LaserScan` | Lidar → SLAM / Nav Firmware | range measurement |
| `/map` | `nav_msgs/msg/OccupancyGrid` | SLAM → Nav Firmware | Environment map |
| `/cmd_vel` | `geometry_msgs/msg/Twist` | Nav Firmware → ESP32 Bridge | Linear velocity commands |
| `/cmd_str` | `std_msgs/msg/String` | Requests FORWARD/BACKWARD/LEFT/RIGHT control from the robot |

### Communication Details

- **Transport:** [Wi-Fi]
- **Message format:** [ROS2 Protocol]
- **QoS:** Reliable

## 4. Localization & Calibration

### Coordinate Frames

The robot uses the following TF hierarchy:

`scan → map → cmd_vel → servo/angle`

- `scan`: Lidar scan node
- `map`: environment map
- `cmd_vel`: velocity command
- `/cmd_str`: publish to robot 

### State Estimation

## 5. Compute Allocation

| Compute Unit | Assigned Workloads | Reason |
|---|---|---|
| ESP32 | Motor control, RDK X5 -> Motor | Handles low-level hardware operations |
| RDK X5 CPU | ROS 2, sensor processing, SLAM, Nav Firmware | Handles system orchestration and navigation |
| RDK X5 BPU | AI detection inference model | Accelerates detection model inference |

**Resource considerations:**
- CPU utilization: Measured
- Memory usage: Measured
- Inference latency: Measured
- Sensor processing rates: target

## 6. Safety & Reliability

### Failure Handling

| Failure | Detection | Expected Response |
|---|---|---|
| Camera disconnected | Frame/Network timeout | Possible network drops |
| Localization failure | Invalid pose / estimator status | Suspend autonomous navigation |
| Navigation failure | Failed navigation action | Stop autonomous movement and report failure |
