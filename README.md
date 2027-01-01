# Autonomous-Quadruped-Assisting-Robot-A.Q.A.R

[![Typing SVG](https://readme-typing-svg.demolab.com?font=IBM+Plex+Mono&pause=1000&color=F79E5B&background=FFC6A100&vCenter=true&width=440&lines=A.Q.A.R.+A+Quadruped+Assisting+Robot)](https://git.io/typing-svg)

> *Built from scratch: No AI Agents, No Premade Builts. Documentations/Guides/3D Models References Included 

**Robotics Dream Keeper Challenge — Winter 2026**

- **Participant:** Mark
- **Project:** RDK X5-Autonomous-Quadruped-Monitoring-Robot
- **Current stage:** Stage 3 — Launch
- **Hardware:** D-Robotics RDK X5 + ESP32 + ESP32-C3 + RaspberryPi-Zero-2W
- **Repository status:** Finished / Small Finalizing Changes

## Project Overview
**Target data flow:**
```text
[ Mapping ]

LiDAR ──▶ ESP32-C3 ──▶ RDK X5 ──▶ SLAM


[ Navigation: Autonomous (With LiDAR) ]

Sensor Input            High-Level Planner          Motion Control
LiDAR ─▶ ESP32-C3 ──────▶ RDK X5 ─▶ EasyNav ──────▶ ESP32 ─▶ Servos


[ Navigation: Manual (Without LiDAR) ]

Manual Input                               Motion Control
Joystick ─▶ ESP32-C3 ──▶ RDK X5 ──────────▶ ESP32 ─▶ Servos
```
_________________________________________________________________________________
**Target Perception Pipeline:**
```text
[ Human Pose Detection (Fully Autonomous) ]

Camera Stream                                          Pose Detection Stack
RaspberryPi-AI-Camera ─▶ RaspberryPi-Zero-2W ──────────▶ RDK X5 ─▶ YOLOv8m Pose Detection
```
_________________________________________________________________________________

For Navigation and Mapping pipeline, RDK X5 performs most of the navigation planning. Meanwhile, both ESP32 and ESP32-C3 handles more of low-level functionalities, with: 
 - ESP32 taking responsibility for robot motion control and status publishing.
 - ESP32-C3 taking responsibility for LiDAR inputs and optional Joystick controls.

For Perception, however, Raspberry Pi Zero 2W takes on the intensive task of receiving AI Camera streams and forwarding it via IP web stream to RDK. RDK X5 would then run custom python program fit with YOLOv8m Pose Detection pipeline.

A.Q.A.R. is built for extended monitoring and assistance, combining efficient path-following with advanced pose detection across the pipelines above. For more informations on system design, ROS 2 interfaces, compute allocation and failure handling refer to: [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ARCHITECTURE.md)

## Full Video Update!
***************************************************************
### **My latest A.Q.A.R video on Multi-Waypoints Navigation and Yolov8m Fall-down Detection Stack!**
[![Watch My latest A.Q.A.R video on Multi-Waypoints Navigation and Yolov8m Fall-down Detection Stack!](src/tn4.png)](https://youtu.be/aV60QgwEVpk)
https://youtu.be/aV60QgwEVpk

**Video Description**: 
This video demonstrate my A.Q.A.R navigation and AI detection stack. It includes Multi-waypoints navigation, Person Fall-down Detection and LINE Message API Notification. On person fall-down detection, robot will pause navigation and send Images and Texts via LINE Messaging API every minute if fall-down detection still detected a person on the ground. If the person that had fallen down got up to his feet, the robot will resume navigation to the next waypoint until another person was detected.

## **Latest Detailed Description on A.Q.A.R Hardware Components!**
[![Watch A.Q.A.R Hardware Components Demonstration and Integration on the Robot](src/tn5.jpg)](https://youtu.be/3nUdkZkm-bU?si=NNn3UIYPnBnvK38U)

https://youtu.be/3nUdkZkm-bU?si=NNn3UIYPnBnvK38U

**Video Description**: 
Explanation of My Quadruped Assisting Robot Components and How it Works and Integrates Together. 

This robot is built to join RDK 2026 Winter Challenge.

For more details about the build and source code you can look in my github:
https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3

## Other Video Updates!
***************************************************************
### **My latest walking robot video with Multi-Waypoints**
[![Watch My latest walking robot video with Multi-Waypoints](src/tn3.png)](https://youtu.be/HZZOqJVW12U)
https://youtu.be/HZZOqJVW12U

### **My latest walking robot video with single way point walking**
[![Watch My latest walking robot video with single way point walking](src/tn.png)](https://youtu.be/ByNSVmKMi0U?si=MIVmINDAOnj_lfjH)
https://www.youtube.com/watch?v=ByNSVmKMi0U

***************************************************************
### **Close up picture of my robot walking**
[![Close up picture of my robot walking](src/tn2.png)](https://youtu.be/kmccFm0IkKU)
https://youtu.be/kmccFm0IkKU

### **These videos marks the completion of [Stage 3](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/README.md#stage-3--launch)**

## Hardware

| Component | Model / Specification | Purpose |
|---|---|---|
| Development board | D-Robotics RDK X5 | Main Computing Hardware |
| Storage | microSD card | System storage and boot firmware |
| ESP32 | ESP32 DEVKIT | Motor Controll |
| ESP32 Expansion Board | - | Easy Servo pins Attachments |
| ESP32C3 | ESP32C3 DEVKIT | LiDAR and Joystick (optional) Forwarder |
| RaspberryPi Zero 2W | RaspberryPi-Zero-2W | MJPEG Stream Hardware |
| RaspberryPi Camera | - | Camera Capture |
| MS200 Lidar | - | LiDAR for Navigation and Mapping |
| SeeedStudio Thumb Joystick | Thumb Joystick V1.1 | Manual Joystick Inputs |
| 3D Parts (for robot) | PETG | Robot foundations |
| Step-down Regulator | LM2596 | Battery Regulator |
| LIPO Battery | 7.4 Volts 1500 mAh | Robot Battery |
| Servo Motors (x12 - Motion , x3 Camera Pan/Tilt) | MicroServo motors | Robot movement |

## Tested Software Environment

| Component | Version / Configuration |
|---|---|
| RDK OS | [RDK OS v3.5.0 Image](https://archive.d-robotics.cc/downloads/os_images/rdk_x5/rdk_os_3.5.0-2026-4-9/rdk-x5-ubuntu22-preinstalled-desktop-3.5.0-arm64.img.xz) |
| Ubuntu | Ubuntu 22.04.5 LTS (GNU/Linux 6.1.83 aarch64) |
| Linux kernel | v6.1.83 |
| CPU architecture | aarch64 |
| Python | 3.15.2 |
| ROS 2 | Humble |
| SLAM | 2.6.10-1jammy.20261124.024826 |
| Nav Firmware | EasyNav-Humble |
| Other dependencies | ffmpeg, micro_ros_agent, ros-humble-topic-tools, ros-humble-slam-toolbox, ros-humble-ros-gz, rf2o_laser_odometry, ros-humble-joint-state-publisher-gui, ros-humble-nav2-simple-commander, ros-humble-easynav-nav2-bridge |

# Stage 1 - Ignite - (Deprecated)

> [!WARNING]
> ### This setup is deprecated. Please follow the latest updates on [Stage 3](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/tree/main#stage-3--launch).

__________________________________________________________________________________________________

### Architecture Explanation

1. **Input:** Image captured from either the USB Camera or the web
2. **Inference / Logic:** Data is processed through the demo programs
3. **Output:** Displayed Via FFmpeg in the terminal

## Prerequisites and Dependencies

### Hardware Requirements

- RDK X5 hardware
- USB webcam
- microSD card and USB MicroSD card reader
- 2x USB cables + Adapters

### Software Requirements

- [RDK OS v3.5.0 Image](https://archive.d-robotics.cc/downloads/os_images/rdk_x5/rdk_os_3.5.0-2026-4-9/rdk-x5-ubuntu22-preinstalled-desktop-3.5.0-arm64.img.xz)
- Python 3.15.2

## Installation and Setup

See the Stage1_setup guide here: 
[Stage1_guide](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/STAGE1_SETUP.md)

# Stage 2 — Build

|Document|Description|
|--------|-----------|
| [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/PROPOSAL.md) | Concepts, Intended Use, Solutions, Progress Status, etc. |
| [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ARCHITECTURE.md) | System Flow, Components, Node_lists, Safety |
| [ROADMAP.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/ROADMAP.md) | Tasks milestones |
| [ENGINEERING_PLAN.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/docs/ENGINEERING_PLAN.md) | BOM, Five Risks, Repo structure |

# Stage 3 — Launch

## First Look

This is my first ROS2 + AI integration project. Therefore, I chose to make a quadruped spider robot. However, I soon notice that I don't have time and resource enough to design everything myself, unlike university undergraduates that have all the things required. That's why, after some research, I've found a [3D robot model](https://www.thingiverse.com/thing:2204279) for my project. There were many people who also uses that model for their own projects, proving that the design actually works.

<p align="center">
  <a href="https://github.com/user-attachments/assets/5bc61089-f664-4ff4-91f5-799c6823968f">
    <img src="https://github.com/user-attachments/assets/5bc61089-f664-4ff4-91f5-799c6823968f" width="850" alt="3D-printed quadruped spider robot">
  </a>
</p>
<p align="center"><sub>Figure 1 — The selected 3D-printed quadruped robot model.</sub></p>

The design use only SG90 hobby servos that cost only about 0.5 USD. Therefor, its a right fit for my project. Printing the model takes about 8 hours.

---

## Hardware Weakpoints

Even though the servos is very cheap. Different servos from different distributers made quality unpredictable. Even though plastic servos are cheap, convenient and lightweight. They are extremely fragile and can breaks easily. In fact, I once bought some servos from a seller whose gears loose before I even ran a single test.

---

## 0. Motion Control and Intended ROS2 Connection

For this project, the requirement that the motor/motion controller must fufils are:

- Communication with RDK X5 via Micro-ROS UDP Agent
- x12 Servo Motor Control
- Weight Distribution

### ESP32 — Motor Controller

After extensive research, I found that ESP32 can be use for Servo control via its GPIO pins easily with the help of its extension board. This discovery changed everything as it makes motion control easier and is also already fitted with Wifi connection capability and can easily be connected via Serial also! The pin alignment is also in the exact position for the servo pins for each legs! Therefor, no extra soldiering is required.

<p align="center">
  <a href="https://github.com/user-attachments/assets/6272fa14-61de-4155-a7c0-0dd76744072b">
    <img src="https://github.com/user-attachments/assets/6272fa14-61de-4155-a7c0-0dd76744072b" width="650" alt="ESP32 and Its Extension Board">
  </a>
</p>
<p align="center"><sub>Figure 2 — ESP32 and Its Extension Board.</sub></p>

### RDK X5 — High-Level Computation

However, when comparing RDK X5 with the printed 3D robot, it dawns on me that fitting RDK X5 onto the board is just not feastable. With that information, we decided to utilise RDK instead for a much more fitting purpose. Letting ESP32 take responsibility for motion control. That is to utilise more of its precious CPU and BPU computational resources by turning it into a high level control where ESP32 and other robot components communicate directly to RDK X5.

<p align="center">
  <a href="https://github.com/user-attachments/assets/22762da4-2b5c-4089-950e-23227d87274d">
    <img src="https://github.com/user-attachments/assets/22762da4-2b5c-4089-950e-23227d87274d" width="480" alt="Camera and LiDAR Selection">
  </a>
</p>
<p align="center"><sub>Figure 3 — Camera and LiDAR Selection.</sub></p>

### Camera and LiDAR — Hardware Selection

Another problem is the LiDAR and Camera size. Initially, I plan to attach USB Webcam and LiDAR onto the spider robot. However, my toy-size robot can't handles that much weight and the removal of RDK make everything required to be wireless. Therefor, I decide to go with something smaller and utilise wifi.

<p align="center">
  <a href="https://github.com/user-attachments/assets/09064593-d126-4698-8462-65612100b262">
    <img src="https://github.com/user-attachments/assets/09064593-d126-4698-8462-65612100b262" width="650" alt="Raspberry Pi Zero 2 W camera setup">
  </a>
</p>
<p align="center"><sub>Figure 4 — Raspberry Pi Zero 2 W camera setup.</sub></p>

### Camera — Raspberry Pi Zero 2 W

At first, I tried ESP32-CAM. However, high framerate came with the cost of low quality and stability. 
Therefor, I found Raspberrypi Zero 2W with its Camera as a more costly but better quality and stable alternative.

<p align="center">
  <a href="https://github.com/user-attachments/assets/38ba8feb-a5a1-40b9-962b-e361b0afcc24">
    <img src="https://github.com/user-attachments/assets/38ba8feb-a5a1-40b9-962b-e361b0afcc24" width="650" alt="MS200 LiDAR and ESP32-C3">
  </a>
</p>
<p align="center"><sub>Figure 5 — MS200 LiDAR with ESP32-C3 interface.</sub></p>

### LiDAR — MS200

For LiDAR, I've found the smallest lightweight LiDAR that I can pay for (MS200). I use ESP32-C3 for recieving raw LiDAR bytes as a LiDAR node.

<p align="center">
  <a href="https://github.com/user-attachments/assets/b9a42447-1989-4835-b3d3-8fb41ef6c375">
    <img src="https://github.com/user-attachments/assets/b9a42447-1989-4835-b3d3-8fb41ef6c375" width="750" alt="LiPo battery and LM2596 voltage regulator">
  </a>
</p>
<p align="center"><sub>Figure 6 — Battery and voltage-regulation hardware.</sub></p>

### Battery and Power Regulation

For Battery and Power Regulation, I use LIPO 1500 mAh battery fitted with LM2596 Regulator.

<p align="center">
  <a href="https://github.com/user-attachments/assets/1636bf5e-1917-47ba-bef0-e5522ae03278">
    <img src="https://github.com/user-attachments/assets/1636bf5e-1917-47ba-bef0-e5522ae03278" width="800" alt="Custom 3D Parts">
  </a>
</p>
<p align="center"><sub>Figure 8 — Custom 3D Parts.</sub></p>

Finally, I've made some [Custom 3D Parts](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/tree/main/Custom_3D_Parts) to fit in the LiDAR and Camera's Pan/Tilt Servos (x2).

<p align="center">
  <a href="https://github.com/user-attachments/assets/dcb174c5-605c-455d-a770-98eb691ccf55">
    <img width="800" alt="Final Robot Design" src="https://github.com/user-attachments/assets/dcb174c5-605c-455d-a770-98eb691ccf55" />
  </a>
</p>
<p align="center"><sub>Figure 9 — Final Robot Design.</sub></p>

After assembling everything together, this is what it would looks like.

## 1. Project Topic Link Layout Architecture

```mermaid
flowchart LR

    %% =========================
    %% BRANCH A: LIDAR
    %% =========================
    subgraph LIDAR["A. LiDAR INPUT BRANCH"]
        direction TB

        MS200["MS200 LiDAR"]
        C3["ESP32-C3<br/>MS200 library<br/>Serial acquisition"]

        AGENT_L["Micro-ROS Agent<br/>UDP LIDAR_PORT"]
        SCAN["/scan<br/>sensor_msgs/msg/LaserScan"]

        STAMP["Scan Timestamp Node<br/>topic_tools transform<br/>RDK X5 system clock"]

        SCAN_STAMPED["/scan_stamped<br/>sensor_msgs/msg/LaserScan"]

        MS200 -->|"UART data"| C3
        C3 -->|"Micro-ROS UDP"| AGENT_L
        AGENT_L --> SCAN
        SCAN --> STAMP
        STAMP --> SCAN_STAMPED
    end

    %% =========================
    %% BRANCH B: MANUAL
    %% =========================
    subgraph MANUAL["B. MANUAL COMMAND BRANCH"]
        direction TB

        INPUT["Terminal / Joystick"]
        MANUAL_PUB["ROS 2 String Publisher<br/>FORWARD / BACKWARD<br/>LEFT / RIGHT"]

        INPUT --> MANUAL_PUB
    end

    %% =========================
    %% ODOMETRY AND TF
    %% =========================
    subgraph ODOM["C. ODOMETRY AND TRANSFORM TREE"]
        direction TB

        RF2O["RF2O Laser Odometry<br/>Scan matching"]
        ODOM_TOPIC["/odom<br/>nav_msgs/msg/Odometry"]

        TF_ODOM["/tf<br/>odom → base_footprint"]

        URDF["robot_state_publisher<br/>URDF"]
        TF_BASE["/tf<br/>base_footprint → base_link"]

        STATIC_TF["static_transform_publisher"]
        TF_LASER["/tf_static<br/>base_link → laser_frame"]

        SCAN_STAMPED -->|"LaserScan"| RF2O
        RF2O --> ODOM_TOPIC
        RF2O -.-> TF_ODOM

        URDF -.-> TF_BASE
        STATIC_TF -.-> TF_LASER
    end

    %% =========================
    %% AUTONOMOUS NAVIGATION
    %% =========================
    subgraph NAV["D. EASYNAV AUTONOMOUS NAVIGATION"]
        direction TB

        MAP["Saved Map<br/>YAML + PNG"]
        MAP_MANAGER["EasyNav Maps Manager"]

        SENSORS["EasyNav SensorsNode<br/>Configured LaserScan input"]

        EASY["EasyNav System<br/>Localizer<br/>Planner<br/>Controller<br/>Recovery"]

        GOAL_RVIZ["RViz2<br/>2D Goal Pose"]
        GOAL_TOPIC["/goal_pose<br/>geometry_msgs/msg/PoseStamped"]

        PATROL["patrolling_node.py<br/>Nav2 BasicNavigator"]

        ACTION["/navigate_to_pose<br/>NavigateToPose action"]

        BRIDGE["easynav_nav2_bridge<br/>Nav2Bridge"]

        CMD_VEL["/cmd_vel<br/>geometry_msgs/msg/Twist"]

        SCAN_STAMPED --> SENSORS
        MAP --> MAP_MANAGER
        MAP_MANAGER --> EASY
        SENSORS --> EASY
        ODOM_TOPIC --> EASY

        TF_ODOM -.-> EASY
        TF_BASE -.-> EASY
        TF_LASER -.-> SENSORS

        GOAL_RVIZ --> GOAL_TOPIC
        GOAL_TOPIC --> EASY

        PATROL -->|"NavigateToPose goal"| BRIDGE
        BRIDGE -->|"GoalManagerClient<br/>native EasyNav interface"| EASY

        EASY -->|"Velocity output"| CMD_VEL
    end

    %% =========================
    %% VELOCITY TO STRING
    %% =========================
    subgraph CONVERTER["E. VELOCITY CONVERSION"]
        direction TB

        VEL2TXT["vel2txt.py<br/>Twist → direction String<br/>raw=True / NumPy decoding"]

        CMD_AUTO["/cmd_str<br/>std_msgs/msg/String"]

        CMD_VEL --> VEL2TXT
    end

    %% =========================
    %% MOTOR CONTROLLER
    %% =========================
    subgraph MOTOR["F. ESP32 MOTOR CONTROL"]
        direction TB

        AGENT_M["Micro-ROS Agent<br/>UDP MOTION_PORT"]

        ESP32["ESP32 DEVKIT<br/>Micro-ROS Client"]

        SERVOS["12 Servo Motors<br/>Quadruped Gait Control"]

        AVAIL["/esp32/availability<br/>std_msgs/msg/Bool"]

        CMD_AUTO --> AGENT_M
        MANUAL_PUB -->|"Manual String commands"| AGENT_M

        AGENT_M --> ESP32
        ESP32 --> SERVOS

        ESP32 -->|"Availability feedback"| AGENT_M
        AGENT_M --> AVAIL
    end

    AVAIL -->|"Command availability gate"| VEL2TXT

    %% =========================
    %% STYLING
    %% =========================
    classDef sensor fill:#dceeff,stroke:#3278b8,color:#142d45
    classDef navigation fill:#e5f4e8,stroke:#36844a,color:#183b21
    classDef control fill:#fff0d9,stroke:#bd8124,color:#53370b
    classDef topic fill:#f0e8ff,stroke:#8153b5,color:#332047
    classDef hardware fill:#eeeeee,stroke:#666666,color:#222222

    class MS200,C3,AGENT_L sensor
    class RF2O,ODOM_TOPIC,TF_ODOM,URDF,TF_BASE,STATIC_TF,TF_LASER navigation
    class MAP,MAP_MANAGER,SENSORS,EASY,GOAL_RVIZ,GOAL_TOPIC,PATROL,ACTION,BRIDGE navigation
    class VEL2TXT,CMD_VEL,CMD_AUTO,INPUT,MANUAL_PUB,AVAIL control
    class SCAN,SCAN_STAMPED,AGENT_M,ESP32,SERVOS hardware
```

## 2. Motion Control & Laser_Scan Software — Challenge 1.1

### Required Dependencies
| Dependency | Version |
|---|---|
| [Micro-ROS-Arduino](https://github.com/markthesuperpro/micro_ros_arduino_unbloated) | latest |
| Micro-ROS-Agent | latest-Humble |
| ROS | Humble |
| [MS200](https://github.com/markthesuperpro/MS200) | latest |
| rf2o_laser_odometry | latest build |
| ros-humble-slam-toolbox | latest build |
| ros-humble-nav2-map-server | latest build |

### 2.1 Robot Motion Control Script
As I said before, because many people use this 3D model for their project, there was many motion control script for vast amount of usage. After some research, I found a [project](https://github.com/reaneprojects-droid/Quadruped-Spider-Robot-ESP32/blob/main/control/spiderbot_main_control.ino) that use ESP32 for the exact same program. This program would later influence my script for the vast majority of the time. However, this project does not utilizes Micro-ROS-Arduino. Therefore, I summarise their script and integrate it into my Micro-ROS-Arduino wrapper and include some calibration for more stable movements. My scripts also have some extras, for example: it publishes availability everytime a new command was sent.

Here's my code: [RDK-X5-A.Q.A.R-Stage2/src/spiderbot.ino](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/src/spiderbot.ino)

**Don't** forget to:
 - set SSID & PASSWORD
 - set AGENT_IP & AGENT_PORT
 - Install all the requirements' libraries
 - Adjust Calibrations
 - Ensure your wifi SSID and RDK X5 board must be in the same network connection! (e.g. ESP32 connects Wifi1, RDK X5 must also be connected to Wifi1)

#### Dev Settings

##### Topics Info
| Topic Name | Topic Type | Default/Starting Value | Subscriber/Publisher |
|---|---|---|---|
| /cmd_str | std_msgs/String | Null | Subscriber |
| /esp32/availability | std_msgs/Bool | True | Publisher |

### 2.2 Robot Motion Micro-ROS-Agent (Receiver Side)
We had now set up the reciever side of the Controller, which is the ESP32 itself. Now, to make it actually recieve commands from us, we must set up an agent running everytime we want to use it:
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 run micro_ros_agent micro_ros_agent udp4 --port ${YOUR PORT} -v6
```
Replace ${YOUR PORT} with the port you put in the Robot Motion Control Script.

#### Sanity Check
To test that "your" script actually work you can run this in a second terminal:

##### Available Commands
| CMD |
|---|
| FORWARD |
| RIGHT |
| LEFT |
| BACKWARD |
| STAND |
| SIT |

Replace 'CMD' with the Available Commands above, don't forget the quotes. 
_________________________________________________________________________________
EX:
ros2 topic pub --once /cmd_vel std_msgs/msg/String "{data: 'FORWARD'}"
_________________________________________________________________________________
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 topic pub --once /cmd_vel std_msgs/msg/String "{data: 'CMD'}"
```

### 2.3 LiDAR Topic Script
Now that we have a working controller. We must obtain surrounding data. For this, I use MS200 Lidar. At first, I plan for using Arduino built-in serial for this. However, its too complicate and takes up a lot of time. That's why I decide to research for a more specific way: Specific Lidar C Library. Within a day, I've stumbled upon the greatest discovery ever made. Deep inside 1 person's [project](https://github.com/Paopao1A/MicroRobot), most noticebly a person called "Paopao1A", managed to use MS200 with his ESP32! With that motivation in mind, I'd borrowed one of his/her code and turn it into a library: [MS200](https://github.com/markthesuperpro/MS200). This library allows me to use pre-set communication via serial between LiDAR and ESP32/ESP32-C3.

Here's my code utilizing that library, for this project: [RDK-X5-A.Q.A.R-Stage2/src/smol_lidar.ino](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/src/smol_lidar.ino)

**Don't** forget to:
 - set SSID (same as Robot Motion Control Script SSID) & PASSWORD
 - set AGENT_IP & AGENT_PORT (PORT need to be different from the one set on Robot Motion Control Script)
 - Install all the requirements' libraries (including [MS200](https://github.com/markthesuperpro/MS200))
 - Adjust LiDAR HZ
 - Ensure your wifi SSID and RDK X5 board (and the Robot Motion Control Script SSID) must be in the same network connection! (e.g. ESP32 connects Wifi1, RDK X5 must also be connected to Wifi1)

#### Dev Settings

##### Topics Info
| Topic Name | Topic Type | Default/Starting Value | Subscriber/Publisher |
|---|---|---|---|
| /scan | sensor_msgs/Laser_scan.h | Null | Publisher |

### 2.4 LiDAR Micro-ROS-Agent (Receiver Side)
This is just like when you run Robot Motion Micro-ROS-Agent, the only differency is the port of the Agent and the sanity check.
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 run micro_ros_agent micro_ros_agent udp4 --port ${YOUR PORT} -v6
```
Replace ${YOUR PORT} with the port you put in the LiDAR Topic Script.

#### Sanity Check
To test that "your" LiDAR script actually work you can run this in a second terminal:
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 topic echo /scan
```

#### Rviz2 visualization
When visualizing in Rviz2 by adding topic /scan and setting fixed frame to laser_frame, you should see:

![laser_frame](evidence/laser_frame.png)
## 3. Preparing Topics for Mapping and Navigation — Challenge 1.2

Keep in mind this will be used in both mapping and navigation. Real-time simulations for navigation and mapping require timestamps. However, timestamps sent from ESP32/ESP32C3 will never be accurate enough. Therefor, we use a custom python script to stamp down os time frames into /scan as /scan_stamped. 

```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash
ros2 run topic_tools transform /scan /scan_stamped sensor_msgs/msg/LaserScan \
'sensor_msgs.msg.LaserScan(header=std_msgs.msg.Header(stamp=rclpy.clock.Clock().now().to_msg(), frame_id=m.header.frame_id), angle_min=m.angle_min, angle_max=m.angle_max, angle_increment=m.angle_increment, time_increment=m.time_increment, scan_time=m.scan_time, range_min=m.range_min, range_max=m.range_max, ranges=m.ranges, intensities=[])' \
-i sensor_msgs std_msgs rclpy --wait-for-start
```
## 4. Mapping — Challenge 1.3
**Ensure you already have /scan_stamped in [Preparing Topics for Mapping and Navigation](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/tree/main#3-preparing-topics-for-mapping-and-navigation)**

### 4.1 Connecting Base_Link to Laser_Frame
This can make mapping easier as there will be less instability
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 run tf2_ros static_transform_publisher 0 0 0 0 0 0 base_link laser_frame
```

### 4.2 RF2O for Conversion of LaserScan to /Odom (Mapping only)
Odom is required for Localization and Navigation as it tells where is the robot right now. Keep in mind and make sure this part have no errors as it the most **important** part yet. Verify your /scan_stamp actually exist
```bash
#Define RF2O parameters
cat > rf2o.yaml <<'EOF'
/**:
  ros__parameters:
    laser_scan_topic: /scan_stamped
    odom_topic: /odom
    publish_tf: true
    base_frame_id: base_link
    odom_frame_id: odom
    init_pose_from_topic: ""
    freq: 10.0
EOF

#Run RF2O
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash
ros2 run rf2o_laser_odometry rf2o_laser_odometry_node \
  --ros-args --params-file ~/rf2o.yaml
```

In Rviz2, you should see when you set fixed frame to base_link:
![odom_mapping](evidence/odom_mapping.png)

### 4.3 SLAM Toolbox
After obtaining /odom, we will now use a specialized mapping algorithm in SLAM Toolbox. A package used for Mapping to create map for later Nav2 usage.

```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash

#Install SLAM
sudo apt-get install ros-humble-slam-toolbox

#Set Slam Parameters
cat > ~/slam_params.yaml <<'EOF'
slam_toolbox:
  ros__parameters:
    use_sim_time: false

    # TF frames
    odom_frame: odom
    map_frame: map
    base_frame: base_link

    # LiDAR
    scan_topic: /scan_stamped

    # Mapping
    mode: mapping

    # Prevent old scans from accumulating
    scan_queue_size: 1
    throttle_scans: 1

    # TF
    restamp_tf: false
    transform_timeout: 0.5
    tf_buffer_duration: 30.0
    transform_publish_period: 0.05

    # Scan processing
    minimum_travel_distance: 0.05
    minimum_travel_heading: 0.05

    # Map
    resolution: 0.05
    map_update_interval: 2.0

    # Memory
    enable_interactive_mode: false
    debug_logging: false

    # Solver
    solver_plugin: solver_plugins::CeresSolver
    ceres_linear_solver: SPARSE_NORMAL_CHOLESKY
    ceres_trust_strategy: LEVENBERG_MARQUARDT
    ceres_loss_function: HuberLoss
EOF

#Launch Slam
ros2 launch slam_toolbox online_sync_launch.py slam_params_file:=$HOME/slam_params.yaml
```

In Rviz2, you should see (fixed frame as map):

![SLAM_mapping](evidence/SLAM_mapping.png)

### 4.4 Save Maps
Save Maps for Navigation
```bash
#Install Nav2 Map Server
Sudo apt install ros-humble-nav2-map-server

#Make Directory
mkdir -p ~/maps

export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash

#Save the map as png + yaml
ros2 run nav2_map_server map_saver_cli \
    -t /map \
    -f ~/maps/rdk_x5 \
    --fmt png \
    --mode raw \
    --ros-args -p save_map_timeout:=10000.0
```

**You should get something like this:**

![map](evidence/rdk_x5.png)

## 5. Navigation — Challenge 1.4
### 5.1 Clone Package Repository
It is very hard and messy to rewrite all the code and directory for each part of the package in this one readme for just 1 package. That's why I decide to upload the entire package as a Repository for easy downloading for everyone and easy explaining for me. Here's the cmd lines for cloning and building the package:
```bash
cd Desktop
git clone github.com/markthesuperpro/quadbot

export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash 
colcon build --symlink-install --packages-select quadbot
```
### 5.2 Start RF2O for Conversion of LaserScan to /Odom (Navigation only)
Odom is required for Localization and Navigation as it tells where is the robot right now. Keep in mind and make sure this part have no errors as it the most **important** part yet. Verify your /scan_stamp actually exist.
```bash
cd Desktop
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash 
source install/setup.bash 
ros2 launch quadbot rf2o.launch.py
```
### 5.3 UDRF model
What is URDF? Well, its short for Unified Robot Description Format, a format that allows us to easily create robot model by just using XML file. In this project, I would use about 20cmx20cmx20cm robot model base on the real estimated robot size. If you want to edit your own, you can edit the description/robot.urdf xml file and you can also follow this [super good guide](https://articulatedrobotics.xyz/tutorials/mobile-robot/concept-design/concept-urdf/) that I also uses. 
```bash
cd Desktop
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash 
source install/setup.bash 
ros2 launch quadbot URDF.launch.py
```

### 5.4 Joint State Publisher
In RVIZ2, joints aren't visualized properly. Therefor, we must run joint state publisher package to fix this problem. 
```bash
sudo apt install ros-humble-joint-state-publisher-gui

export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash 
ros2 run joint_state_publisher_gui joint_state_publisher_gui
```
| ![Without Joint Publisher](evidence/Without_Joint_Publisher.png) | ![With Joint Publisher](evidence/With_Joint_Publisher.png) |
| :---: | :---: |
| **Without Joint Publisher** | **With Joint Publisher** |

### 5.5 EasyNav Setup
Since I'm a middle school student, Nav2 is a very big obstacle to me. Even with the default starting configuration, it makes my brain explode by just the amounts of configurations it has. Therefor, I decide to use [EasyNav](https://easynavigation.github.io/0.5.0/), which is so much practical and simpler than Nav2.
```bash
sudo apt install ros-humble-easynav \
  ros-humble-easynav-costmap-maps-manager \
  ros-humble-easynav-costmap-localizer \
  ros-humble-easynav-costmap-planner \
  ros-humble-easynav-regulated-pp-controller

#localizer required for this configuration
sudo apt install ros-humble-easynav-mhamcl-localizer
```

### 5.6 EasyNav Bringup
EasyNav Bringup is just like Nav2 Bringup, however its much easier to read. It run the localizer, planner, navigator and map manager in one
```bash
export ROS_DOMAIN_ID=0
source /opt/ros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash
cd Desktop
source install/setup.bash 
ros2 run easynav_system system_main --ros-args --params-file  /home/sunrise/Desktop/quadbot/rdk_x5.params.yaml
```
### 5.7 EasyNav Controller Bridge
We now have Easynav, URDF, R2FO running. However, how do we get the robot to follow the plan path? Well, first we need to know what is /cmd_vel. /cmd_vel consists of 6 velocity datas: linear.x, linear.y, linear.z, angular.x, angular.y, angular.z. However, because our robot can't fly or climb: linear.z, angular.x, and angular.y is always 0.0. Luckily, I've created a python script that reads linear.x,linear.y and angular.z and translates it to FORWARD, LEFT, RIGHT commands so you don't need to do it yourself. This is also the part where the /esp/availability topic will be used as boolean to check the robot status between each sending of data:

```bash
export ROS_DOMAIN_ID=0
source /opt/ros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash
cd Desktop
source install/setup.bash 
python3 /quadbot/launch/vel2txt.py
```
After this, you can go into rviz2 (command down below, in second terminal) and explore your would by selecting 2D Goal Pose. 

```bash
export ROS_DOMAIN_ID=0
source /opt/ros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
source ~/ros2_ws/install/setup.bash
rviz2
```

#### However, what if you want the robot to patrol accross waypoints?
Well, I've actually had some problems with that. EasyNav expose goalmanangerpy as a python library for setting waypoints. However, I've always encounters errors using it. Therefor, I decide to use Nav2 simple commander for setting the waypoints and use Easynav Nav2 bridge for EasyNav connection. It was a great success.

Terminal 1 (bridge):
```bash
#Install nav2 simple commander
sudo apt install ros-humble-nav2-simple-commander 

#Install Easynav Nav2 bridge
sudo apt install ros-humble-easynav-nav2-bridge

#Run the bridge
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
ros2 run easynav_nav2_bridge nav2_bridge_main
```

Terminal 2 (Waypoint Publisher):
```bash
export ROS_DOMAIN_ID=0
source /opt/tros/humble/setup.bash
source ~/uros_ws/install/local_setup.bash
cd Desktop
source install/setup.bash 
python3 /quadbot/launch/patrolling_node.py
```

## 5. Yolov8m Pose Fall-down detection — Challenge 1.5
How does Yolov8m pose detection works? Well, it's simply just a neutral-network model that takes in images and predict human poses as keypoints. In this project we will use specially-trained RDK X5 compatible model (Yolov8m) with D-robotics own [Ultralytics library](https://github.com/D-Robotics/rdk_model_zoo/blob/rdk_x5/samples/vision/ultralytics_yolo/runtime/python/ultralytics_yolo_pose.py). How does the predicted Datas work? Well, it's an 2d array of 3 indices: People, X/Y, and Confidences. For this project, we will use for all people, so that its not too specific. For X,Y image coordinates and Confidences, its comes with its own arrays of indices, you can look at the Visual Chart [here](https://datatorch.io/resources/coco-keypoints). In python, the array poses would look like this: person[:,:2] (for person in keypoints). As interesting that is, fall-down detection is interesting in a special way. For this project, we'll use waist and shoulder's X and Y difference. 

In this implementation, we require MJPEG stream in which most of the boards and OSes already had package for that. For this project, We will be using raspberrypi AI camera as our sensory reciever and stream it to our RDK X5. There are 2 ways to do this: 
 - Write our own code from scratch in python (Hardness - Medium, Time_Taken - Long, Code_Confidence - 0%)
 - Use premade packages (Hardness - Easy, Time_Taken - Microseconds, Code_Confidence - 50%)

That's why in this implementation, we're using this package that utilise rpicam [rpicam-stream](https://github.com/lpla/rpicam-mjpeg-http). After installation, you can just run its streaming function and connect to its IP in the script below: e.g. /usr/local/bin/rpicam-mjpeg-http.py --host 0.0.0.0 --port 8080 --width 480 --height 320 --framerate 25 --quality 89. 

We can also register a startup systemd script for automatic connection. Using this steps:

______________________________________________________________________________________________
#Create Startup Script
```bash
sudo nano /etc/systemd/system/startup-command.service
```

______________________________________________________________________________________________
#After Editing
Ctrl-O  Save,  Ctrl-X  Close

______________________________________________________________________________________________
#register the script
```bash
sudo systemctl daemon-reload
sudo systemctl enable --now startup-command.service
```
______________________________________________________________________________________________
______________________________________________________________________________________________
**Now everytime you restart your raspberrypi it open the streams for you automatically!**
______________________________________________________________________________________________
______________________________________________________________________________________________

Now here's the AI script for RDK:

[Yolo_Pose_Estimate_Full](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/tree/main/src)

**Don't** forget to:
 - set Fixed MJPEG Stream IP
 - Install all the requirements' libraries (including D-robotics [Ultralytics library](https://github.com/D-Robotics/rdk_model_zoo/blob/rdk_x5/samples/vision/ultralytics_yolo/runtime/python/ultralytics_yolo_pose.py))
 - Adjust Threshold
 - Source ROS2! and set 'export LINE_CHANNEL_ACCESS_TOKEN', replace the UID!
 - Download the model using [this bash file](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/evidence/model_download.bash) before hand.

We had also benchmarked our models with OpenCV getTickCount():

![Benchmark](evidence/Python_Yolov8m_Pose_Detection.png)
**As you can see, we are able to achieve 15-20 FPS utilizing the BPU**

This is how our script works:
 1. Recieve MJPEG Image Stream from Raspberry Pi
 2. Import model from bash install .cache, bash file can be found [here](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage3/blob/main/evidence/model_download.bash)
 3. Enable BPU for AI Inference Accerelation
 4. Configure the Availability node so that robot can stop on detection of human who had fallen down.
 5. Set LINE (Messaging Platform) token for line bot. You can have a look at this [guide](http://developers.line.biz/en/docs/messaging-api/getting-started/).

Follow that and you should encounter something like this:

![Line Bot Setup](evidence/Line_Bot_Setup.png)


 6. Fall down detection by setting threshold for comparing X,Y differences of Pose.
 7. Publish Availability as False so the robot stop on human detection
 8. Send line bot message with LINE_CHANNEL_ACCESS_TOKEN for Alert.

You should get something like this:
---
![QuadBotMonitor](evidence/QuadBotMonitor.png)

# Others

## Results and Verification

| Test | Configuration | Actual Result | Status |
|---|---|---|---|
| Camera Stream Connection | Camera Latency Test - ok. | 10-30 FPS | COMPLETE |
| AI inference | YOLOv8m Pose + BPU | 10-15 FPS | COMPLETE |
| Actuator | - | 90 degree calibration. | COMPLETE |

### Performance Measurements

| Metric | Measurement | Test Conditions |
|---|---|---|
| BPU utilization | 20-30% | YOLOv8m Pose Detection |
| Memory usage | Memory Usage 60%, 3.09GiB/6GiB  | Navigation Idle |
| Temperature | 20°C | System Idle |
| Power consumption | 5 Volts 5 Amps | System Idle |

### Additional Evidence

- [Demonstration video](https://youtu.be/ByNSVmKMi0U?si=MIVmINDAOnj_lfjH)

## Next Challenge Stages

| Stage | Planned development | Status |
|---|---|---|
| Stage 1 — Ignite | Initial hardware and AI demonstration | COMPLETED |
| Stage 2 — Build | Further development and integration | COMPLETED |
| Stage 3 — Launch | Complete project demonstration and evaluation | COMPLETED |

## License

This project's original materials are licensed under MIT License.

See [LICENSE](LICENSE) for details.

Third-party components remain subject to their respective licenses.

## Challenge Information

**Program:** Robotics Dream Keeper Challenge 2026 Winter

**Organizer:** D-Robotics

**Current stage:** Stage 3

- [Official Challenge Repository](https://github.com/D-Robotics/Robotics-Dream-Keeper-Challenge-Winter)
- [Project Showcase](https://github.com/D-Robotics/Robotics-Dream-Keeper-Challenge-Winter/blob/main/projects/Mark_Autonomous-Quadruped-Assisting-Robot-A.Q.A.R.md)
- [Community Update](https://discord.com/channels/1300358874280230994/1503706103752429618/threads/1565947368782831757)

To anyone using any dependencies or have any question, you can contact me here :) : markthepro77@gmail.com
