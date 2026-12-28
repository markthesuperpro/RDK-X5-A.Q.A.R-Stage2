# Autonomous-Quadruped-Assisting-Robot-A.Q.A.R

[![Typing SVG](https://readme-typing-svg.demolab.com?font=IBM+Plex+Mono&pause=1000&color=F79E5B&background=FFC6A100&vCenter=true&width=440&lines=A.Q.A.R.+A+Quadruped+Assisting+Robot)](https://git.io/typing-svg)

> *Built from scratch: No AI Agents, No Premade Builts. Documentations/Guides/3D Models References Included 

**Robotics Dream Keeper Challenge — Winter 2026**

- **Participant:** Mark
- **Project:** RDK X5-Autonomous-Quadruped-Monitoring-Robot
- **Current stage:** Stage 3 — Launch
- **Hardware:** D-Robotics RDK X5 + ESP32 + ESP32C3 + RaspberryPi-Zero-2W
- **Repository status:** Finalizing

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

A.Q.A.R. is built for extended monitoring and assistance, combining efficient path-following with advanced pose detection across the pipelines above. For more informations on system design, ROS 2 interfaces, compute allocation and failure handling refer to: [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/ARCHITECTURE.md)

## Hardware

| Component | Model / Specification | Purpose |
|---|---|---|
| Development board | D-Robotics RDK X5 | Main computing platform |
| Storage | microSD card | System storage and Boot Firmware |
| ESP32 | ESP32 DEVKIT | Motor Controller |
| ESP32C3 | ESP32C3 DEVKIT | Joystick and Lidar Inputs Forwarder |
| RaspberryPi Zero 2W | RaspberryPi-Zero-2W | Camera Inputs Streamer |
| RaspberryPi AI Cam | Official Raspberrypi AI Cam Model | Camera Inputs Capture |
| MS200 Lidar | MS200 Lidar | Lidar Scan for Navigation and Mapping |
| SeeedStudio Thumb Joystick | Thumb Joystick V1.1 | Manual Joystick Inputs |
| 3D Parts (for robot) | PETG | Robot foundations |
| Servo Motors | MicroServo motors | Robot movement |

### Hardware Setup

![Hardware setup](evidence/hardware.png)
*stage 3*

**Connection details:**
| Component | Connection | Purpose |
|---|---|---|
| MicroSD card | MicroSD card port | System storage and Boot Firmware |
| ESP32 | UDP | Motor Controller |
| USB power supply cable | USB cable + Adapter | Charging RDK |


## Tested Software Environment

| Component | Version / Configuration |
|---|---|
| RDK OS | [RDK OS v3.5.0 Image](https://archive.d-robotics.cc/downloads/os_images/rdk_x5/rdk_os_3.5.0-2026-4-9/rdk-x5-ubuntu22-preinstalled-desktop-3.5.0-arm64.img.xz) |
| Ubuntu | Ubuntu 22.04.5 LTS (GNU/Linux 6.1.83 aarch64) |
| Linux kernel | v6.1.83 |
| CPU architecture | aarch64 |
| Python | 3.15.2 |
| ROS 2 | Humble |
| SLAM | TBD |
| Nav Firmware | EasyNav-Humble |
| Other dependencies | ffmpeg* |

# Stage 1 - Ignite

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
[Stage1_guide](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/STAGE1_SETUP.md)

# Stage 2 — Build

The next step is to start connecting each of the components and wrapping things up.

|Document|Description|
|--------|-----------|
| [PROPOSAL.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/PROPOSAL.md) | Concepts, Intended Use, Solutions, Progress Status, etc. |
| [ARCHITECTURE.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/ARCHITECTURE.md) | System Flow, Components, Node_lists, Safety |
| [ROADMAP.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/ROADMAP.md) | Tasks milestones |
| [ENGINEERING_PLAN.md](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/blob/main/docs/ENGINEERING_PLAN.md) | BOM, Five Risks, Repo structure |

https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2
## Results and Verification

Record actual observations from your experiments.

| Test | Configuration | Actual Result | Status |
|---|---|---|---|
| System boot | N/A | System boot successfully | ok. |
| Network / SSH | Enabled | Successful SSH | working. |
| Sensor | Webcam connected | Can transmit Photo and Video | working. |
| AI inference (#TODO) | N/A | N/A | N/A |
| Actuator | Enabled | Working, 90 degree test and calibration test yeild great result. | working. |

### Performance Measurements (#TODO)

Only include measurements you have actually taken.

| Metric | Measurement | Test Conditions |
|---|---|---|
| Inference latency | N/A | - |
| Inference throughput | N/A | - |
| CPU utilization | N/A | - |
| BPU utilization | N/A | - |
| Memory usage | N/A | - |
| Temperature | N/A | - |
| Power consumption | N/A | - |

### Additional Evidence

- [Demonstration video](YOUR_VIDEO_LINK) - (#TODO)
- [Detailed experiment report](https://github.com/markthesuperpro/RDK-X5-A.Q.A.R-Stage2/tree/main/docs)

## Next Challenge Stages

| Stage | Planned development |
|---|---|
| Stage 1 — Ignite | Initial hardware and AI demonstration |
| Stage 2 — Build | Further development and integration |
| Stage 3 — Launch | Complete project demonstration and evaluation |

## License

This project's original materials are licensed under MIT License.

See [LICENSE](LICENSE) for details.

Third-party components remain subject to their respective licenses.

## Challenge Information

**Program:** Robotics Dream Keeper Challenge 2026 Winter

**Organizer:** D-Robotics

**Current stage:** Stage 2

- [Official Challenge Repository](https://github.com/D-Robotics/Robotics-Dream-Keeper-Challenge-Winter)
- [Project Showcase](https://github.com/D-Robotics/Robotics-Dream-Keeper-Challenge-Winter/blob/main/projects/Mark_Autonomous-Quadruped-Assisting-Robot-A.Q.A.R.md)
- [Community Update](https://discord.com/channels/1300358874280230994/1503706103752429618/threads/1565947368782831757)
