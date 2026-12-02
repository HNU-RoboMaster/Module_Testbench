# MC02的模块测试平台

本项目用于实现车辆各执行机构的独立调试、功能验证及性能测试，为后续整车系统集成提供支持

## 开发板参数配置

| 项目 | 配置 |
| --- | --- |
| 开发板 | 达妙 DM-MC-Board02 |
| 主控 MCU | STM32H723VGT6（Cortex-M7） |
| 系统主频（SYSCLK） | 480 MHz（HSE 24 MHz 经 PLL：M=2 / N=40 / P=1） |
| 内核与 AHB 时钟（HCLK） | 240 MHz（SYSCLK 2 分频） |
| APB1 / APB2 / APB3 / APB4 | 120 MHz（HCLK 2 分频） |
| 运行方式 | 裸机（无 RTOS），主循环轮询 + 中断 |
| 通信外设 | FDCAN1（即 CAN1 总线，经典 CAN 帧格式，1 Mbps，PD0 = RX，PD1 = TX，RX FIFO0 中断接收） |
| 系统时基 | TIM4 1 ms 更新中断 |
| 调试接口 | SWD（PA13 = SWDIO，PA14 = SWCLK） |

## 项目架构

```text
Core/Src/main.c          启动入口：外设初始化、模块注册、主循环调度
Core/                    CubeMX 生成的外设初始化与中断处理
Usr/
├── rm_config.h          总配置文件入口：PID 参数、目标转速、任务周期、电机注册宏
├── modules/             模块层（与具体任务无关，可复用）
│   ├── DJI_MOTOR/       DJI 电机驱动：注册、CAN 收发、反馈解析、控制帧打包
│   ├── PID/             通用位置式 PID 控制器
│   └── Time_Base/       TIM4 1 ms 全局时基
└── tasks/               任务层（面向具体机构）
    └── motor_task/      电机任务：双环 PID 计算与周期调度
```

- **任务层 → 模块层**单向依赖：任务层调用模块层接口，模块层不反向依赖任务层。
- **总配置文件入口**：[Usr/rm_config.h](Usr/rm_config.h)。双环 PID 参数、目标转速与减速比、任务周期、电机数量以及每个电机的 CAN 句柄 / 类型 / 收发 ID / 控制回调均在此集中定义。
- **新增电机**：在 `rm_config.h` 中增加 `MOTORn_*` 宏并修改 `MOTOR_NUM`，再在 `motor_task.c` 的 `motor_config_table` 中补齐对应下标的位点。

## 任务配置

- 裸机时间片调度：`main.c` 主循环持续调用任务，任务内部基于 `time_base_tick` 判断执行周期。
- 电机任务 `motor_task`：周期 500 Hz（2 ms，由 `MOTOR_TASK_PERIOD_MS` 配置）。
- 上电启动流程：
  1. 外设初始化：GPIO → FDCAN1 → TIM4
  2. `time_base_init()` 启动 1 ms 系统时基
  3. `FDCAN1_Start()` 启动 CAN 并使能接收中断
  4. `HAL_Delay(5000)` 上电等待 5 秒（调试预留，测试时注意不要误判为卡死）
  5. `Motor_Init()` 注册双环 PID 与电机实例
  6. 进入 `while (1)` 主循环执行 `motor_task()`

## 当前分支测试机构

- 机构：哨兵拨弹盘
- 电机：M3508（C620 电调）
- CAN 接收 ID：0x201（电机 ID 1），控制帧：0x200
- 减速比：268 / 17
- 目标转速：输出轴 60 rpm（`MOTOR_TARGET_SPEED_RPM`），内部换算为转子角速度（°/s）作为 `motor_speed_ref`，负号表示方向
- 控制方式：速度环单环闭环，500 Hz更新 输出电流给定
- 测试模式：连发+堵弹反转
- 相关参数：见rm_config

## 已移植的测试模块

- **DJI_MOTOR**：DJI 智能电机驱动，支持 M2006 / M3508 / GM6020；静态池最多注册 14 个实例；按电机 ID 自动分组打包 0x1FF / 0x200 / 0x2FF 三帧控制报文；反馈解析编码器、转速、电流、温度，并带一阶低通滤波。
- **PID**：通用位置式 PID 控制器，支持积分限幅、梯形积分、微分先行、微分滤波、变速积分、输出滤波与堵转检测等改进项。
- **Time_Base**：基于 TIM4 的 1 ms 全局系统时基，供任务调度与 PID 计算时间间隔使用。
