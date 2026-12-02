//
// Created by 星燕雪球 on 2026/11/28.
//

#ifndef MAGAZINE_TEST_RM_CONFIG_H
#define MAGAZINE_TEST_RM_CONFIG_H

/* ------------- 双环 PID 参数初调(输出轴 MOTOR_TARGET_SPEED_RPM,减速比 MOTOR_GEAR_RATIO) ------------- */
/* 外环:角度环(位置误差° -> 速度给定°/s) */
#define PID_ANGLE_KP              0.0f    // 比例系数
#define PID_ANGLE_KI              0.0f    // 积分系数
#define PID_ANGLE_KD              0.0f    // 微分系数
#define PID_ANGLE_MAX_OUT         0.0f    // 输出限幅(速度给定,°/s,高于目标 MOTOR_TARGET_SPEED_RPM×MOTOR_GEAR_RATIO×RPM_TO_DPS)
#define PID_ANGLE_DEAD_BAND       0.0f    // 死区
#define PID_ANGLE_INTEGRAL_LIMIT  0.0f    // 积分限幅(位置环未启用积分时无效)

/* 内环:速度环(速度误差°/s -> 电流值) */
#define PID_SPEED_KP              3.0f    // 比例系数(10 时出现约 48Hz 极限环,降回 3)
#define PID_SPEED_KI              0.05f   // 积分系数(0.3 加剧振荡,大幅降低)
#define PID_SPEED_KD              0.0f    // 微分系数
#define PID_SPEED_MAX_OUT         8000.0f // 输出限幅(C620 电流值,约 9.8 A,接近额定 10 A)
#define PID_SPEED_DEAD_BAND       0.0f    // 死区
#define PID_SPEED_INTEGRAL_LIMIT  2000.0f // 积分限幅(需启用 PID_Integral_Limit)

/* ------------------------- 转速设定 ------------------------- */
// 哨兵拨弹盘
#define MOTOR_TARGET_SPEED_RPM 60.0f            // 目标转速(输出轴,rpm)
#define MOTOR_GEAR_RATIO       (268.0f / 17.0f) // 减速比(总减速比 268/17)
#define RPM_TO_DPS             6.0f             // 转速转换(1 rpm = 6 °/s)

/* ------------------------- 堵转反转配置 ------------------------- */
#define MOTOR_STALL_CURRENT_THRESHOLD 8000.0f // 堵转电流判断阈值(反馈原始值,±16384 对应 ±20A,约 7.3A)
#define MOTOR_REVERSE_SPEED_RPM       20.0f  // 反转转速(输出轴,rpm,正负按反转方向填写)
#define MOTOR_REVERSE_TIME_MS         120U  // 反转持续时间(ms,时间到后下一周期仍超阈值则继续反转)

/* ------------------------- 任务配置 ------------------------- */
#define MOTOR_TASK_PERIOD_MS 2U // 电机任务周期:500Hz

/* ------------------------- 电机注册配置 ------------------------- */
#define MOTOR_NUM 1 // 需要注册的电机数量(每个电机对应一个控制器、一组双环 PID)

/* 电机 0 配置(增加电机时,在 motor_task.c 配置表中补充对应下标的位点) */
#define MOTOR0_CAN     (&hfdcan1)
#define MOTOR0_TYPE    M3508    //M2006;M3508;G6020
#define MOTOR0_RX_ID   0x201U
#define MOTOR0_CONTROL motor_control_callback

#endif //MAGAZINE_TEST_RM_CONFIG_H
