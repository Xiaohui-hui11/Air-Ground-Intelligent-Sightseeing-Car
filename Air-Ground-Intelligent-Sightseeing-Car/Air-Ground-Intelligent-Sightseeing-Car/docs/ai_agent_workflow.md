# AI / Agent 工作流说明

## 1. Agent 设计目标

本项目中的 AI / Agent 能力主要用于辅助开发、任务规划和运行复盘，不直接替代底层实时控制。实时控制由 Stellar SR6 P3 MCU 执行，AI Agent 侧重于生成规划建议、分析任务日志、总结异常原因和辅助文档生成。

## 2. 多 Agent 协作流程

```text
用户输入观光任务
  -> Planner Agent 生成路径与任务计划
  -> Safety Evaluator Agent 检查任务安全边界
  -> Control Advisor Agent 给出控制参数建议
  -> MCU 执行地面与飞行控制
  -> Log Summary Agent 分析任务日志
  -> Documentation Agent 生成报告与项目材料
```

## 3. 主要 Agent 职责

### Planner Agent

根据景区路线、起飞区域、降落区域和观光目标生成任务计划。

### Safety Evaluator Agent

检查任务中的电量、姿态、障碍物、通信和飞行边界风险。

### Control Advisor Agent

根据历史运行数据，对路径跟踪参数、避障阈值、悬停高度和巡航速度提出优化建议。

### Log Summary Agent

对任务日志进行自动复盘，提取异常事件、状态切换记录和任务完成情况。

### Documentation Agent

自动生成 README、系统说明、竞赛申报材料、答辩文稿和测试报告。

## 4. Token Plan

单次完整控制与数据处理流程预计消耗约 **300 万 Token**，主要用于：

- 地图与路径任务分析；
- 多轮状态数据评估；
- 异常日志诊断；
- 控制参数优化建议；
- 文档、报告和答辩材料生成。

## 5. 与 MCU 控制的关系

AI Agent 提供的是规划、分析和辅助决策能力；实时闭环控制、安全保护和底层执行仍由 MCU 与本地控制逻辑完成，以保证系统确定性和稳定性。
