# 基于 Stellar SR6 P3 MCU 的空地一体智能观光飞行汽车系统

> Air-Ground Integrated Intelligent Sightseeing Flying Car based on Stellar SR6 P3 MCU

## 1. 项目简介

本项目设计并实现一款基于 **Stellar SR6 P3 MCU** 的空地一体智能观光飞行汽车系统，融合地面移动与垂直起降飞行能力，面向景区观光、园区巡检、低空经济展示等场景。

系统以 **SR6 P3** 作为核心控制单元，统一调度地面行驶、飞行控制、传感器采集、无线图传、远程控制与安全管理任务。地面模式下，车辆具备路径跟踪与基础避障能力；进入指定观光区域后，系统可自主完成起飞、悬停巡航、视频采集、无线图传及降落等飞行任务。通过多传感器融合与状态机控制，系统实现陆空模式平滑切换与异常保护。

## 2. 项目解决的核心痛点

传统景区观光车通常存在路线固定、视角单一、覆盖范围有限和人工操控成本较高等问题；而单一无人机巡检又缺乏地面持续移动能力，续航和任务连续性受限。本项目通过“地面移动 + 垂直起降 + 低空巡航 + 视频采集”的一体化设计，使观光平台既能在地面稳定行驶，又能在指定区域进行低空观光和巡检，从而提升游客体验、扩展巡检范围，并降低重复人工操作成本。

## 3. 核心功能

| 功能模块 | 功能说明 |
| --- | --- |
| 地面自主行驶 | 支持路径跟踪、基础避障、地面速度控制和任务状态反馈 |
| 垂直起降飞行 | 支持自主起飞、悬停巡航、视频采集和自主降落 |
| 多传感器融合 | 融合超声波、视觉、IMU、电量、通信状态等数据 |
| 状态机控制 | 管理地面、起飞、飞行、降落和安全保护等状态 |
| 无线图传 | 支持观光画面采集与无线回传 |
| 远程控制 | 支持远程任务控制、状态查看和异常处理 |
| 安全管理 | 支持低电量、姿态异常、通信中断、障碍物风险等保护策略 |

## 4. 系统架构

```text
+------------------------------------------------------+
|                 远程控制端 / 图传接收端               |
+--------------------------+---------------------------+
                           |
                           | 无线通信 / 视频图传
                           |
+--------------------------v---------------------------+
|              Stellar SR6 P3 MCU 核心控制层            |
+------------------------------------------------------+
| 状态机控制 | 路径跟踪 | 飞行控制 | 传感器融合 | 安全管理 |
+------------------------------------------------------+
| 电量检测   | 姿态检测 | 通信检测 | 视频采集   | 日志记录 |
+------------------------------------------------------+
       |                  |                   |
       |                  |                   |
+------v-------+   +------v-------+   +-------v------+
| 地面移动模块 |   | 垂直起降模块 |   | 图像采集模块 |
+--------------+   +--------------+   +--------------+
```

## 5. 核心逻辑流程

```text
系统启动
  |
  v
初始化 SR6 P3 MCU、传感器、通信模块、执行机构
  |
  v
进入地面行驶模式
  |
  v
路径跟踪 + 基础避障
  |
  v
到达指定观光区域
  |
  v
状态机判断起飞条件：电量、通信、姿态、障碍物、任务区域
  |
  +-- 不满足 --> 保持地面模式或进入安全保护模式
  |
  +-- 满足 ----> 切换至起飞模式
                  |
                  v
               自主起飞
                  |
                  v
               悬停巡航
                  |
                  v
          视频采集 + 无线图传
                  |
                  v
               自主降落
                  |
                  v
              返回地面模式
```

## 6. AI / Agent 辅助构建说明

本项目可结合 AI Agent 完成路径规划建议、运行状态分析、异常日志总结、控制参数调优建议和项目文档生成。Agent 工作流包括：

1. **Planner Agent**：根据景区地图、观光区域和安全边界生成任务计划；
2. **Control Advisor Agent**：分析路径跟踪、避障和飞行状态数据，给出控制参数优化建议；
3. **Safety Evaluator Agent**：检查低电量、姿态异常、通信中断和障碍物风险；
4. **Log Summary Agent**：自动总结任务日志，生成飞行报告和故障分析；
5. **Documentation Agent**：生成 GitHub 文档、竞赛说明、答辩材料和项目总结。

单次完整控制与数据分析流程预计可消耗约 **300 万 Token**，主要用于路径规划、多轮状态分析、任务日志评估、异常诊断和文档生成。该能力可帮助团队提升开发效率、减少人工复盘时间，并持续沉淀可复用的观光与巡检任务模型。

## 7. 项目目录结构

```text
Air-Ground-Intelligent-Sightseeing-Car/
├── README.md
├── PROJECT_FORM.md
├── LICENSE
├── CMakeLists.txt
├── .gitignore
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
│   ├── system_design.md
│   ├── hardware_design.md
│   ├── software_flow.md
│   └── ai_agent_workflow.md
├── include/
│   ├── config.h
│   ├── state_machine.h
│   ├── ground_control.h
│   ├── flight_control.h
│   ├── sensor_fusion.h
│   ├── communication.h
│   ├── safety_manager.h
│   └── video_module.h
├── src/
│   ├── main.c
│   ├── state_machine.c
│   ├── ground_control.c
│   ├── flight_control.c
│   ├── sensor_fusion.c
│   ├── communication.c
│   ├── safety_manager.c
│   └── video_module.c
├── tools/
│   └── log_analyzer.py
└── images/
    └── .gitkeep
```

## 8. 快速开始

### 8.1 克隆仓库

```bash
git clone https://github.com/your-name/Air-Ground-Intelligent-Sightseeing-Car.git
cd Air-Ground-Intelligent-Sightseeing-Car
```

### 8.2 本地仿真编译

本仓库中的 C 代码为平台无关的状态机与控制流程演示，可在 PC 上进行基础编译和逻辑仿真。

```bash
mkdir -p build
gcc -std=c11 -Wall -Wextra -Iinclude src/*.c -o build/sim_demo
./build/sim_demo
```

或使用 CMake：

```bash
cmake -S . -B build
cmake --build build
./build/air_ground_demo
```

### 8.3 上传到 GitHub

```bash
git init
git add .
git commit -m "Initial commit: air-ground intelligent sightseeing car"
git branch -M main
git remote add origin https://github.com/your-name/Air-Ground-Intelligent-Sightseeing-Car.git
git push -u origin main
```

## 9. 后续优化方向

- 引入更高精度定位模块，提高地面路径跟踪精度；
- 增强视觉识别能力，实现更复杂的障碍物识别；
- 优化飞行姿态控制算法，提高悬停与巡航稳定性；
- 增加自动返航、电子围栏和任务中断恢复机制；
- 建立任务日志可视化系统，用于运行数据分析；
- 结合 AI Agent 进行路径规划、异常诊断和控制参数自动优化。

## 10. 注意事项

本项目定位为学习、竞赛、教学和原型验证项目。若用于实际飞行、载人、景区运营或商业部署，应严格遵守当地关于低空飞行、无人机、车辆安全、无线通信和景区运营的相关法规，并进行充分的安全测试与认证。
