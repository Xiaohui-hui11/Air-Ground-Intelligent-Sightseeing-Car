# 软件流程说明

## 1. 软件模块

| 模块 | 文件 | 功能 |
| --- | --- | --- |
| 主程序 | `src/main.c` | 初始化系统并运行主循环 |
| 状态机 | `state_machine.c/h` | 管理地面、起飞、飞行、降落和安全状态 |
| 地面控制 | `ground_control.c/h` | 路径跟踪、速度控制和基础避障 |
| 飞行控制 | `flight_control.c/h` | 起飞、悬停、巡航和降落控制 |
| 传感器融合 | `sensor_fusion.c/h` | 汇总电量、姿态、障碍物、通信等状态 |
| 通信模块 | `communication.c/h` | 遥测数据发送和远程控制接口 |
| 安全管理 | `safety_manager.c/h` | 异常检测和保护策略 |
| 视频模块 | `video_module.c/h` | 视频采集和图传接口 |

## 2. 主循环流程

```text
初始化系统
  -> 读取传感器数据
  -> 执行安全检查
  -> 更新状态机
  -> 执行对应模式控制任务
  -> 发送遥测数据
  -> 记录任务日志
  -> 下一周期
```

## 3. 状态切换条件

| 当前状态 | 切换条件 | 下一状态 |
| --- | --- | --- |
| GROUND_MODE | 到达观光区域且满足起飞条件 | TAKEOFF_MODE |
| TAKEOFF_MODE | 起飞高度达到阈值 | FLIGHT_MODE |
| FLIGHT_MODE | 巡航任务完成或电量偏低 | LANDING_MODE |
| LANDING_MODE | 降落完成 | GROUND_MODE |
| 任意状态 | 出现异常 | SAFE_MODE |
