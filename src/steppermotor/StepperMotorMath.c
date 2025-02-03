/*********************************************************************************************************
*                          Copyright (c), 2002-2024, yuwell Co. , Ltd
*    ___                             _   _               ____               ___           _
*   |_ _|_ __  _ __   _____   ____ _| |_(_) ___  _ __   |  _ \ ___  ___    |_ _|_ __  ___| |_
*    | || '_ \| '_ \ / _ \ \ / / _` | __| |/ _ \| '_ \  | |_) / _ \/ __|    | || '_ \/ __| __|
*    | || | | | | | | (_) \ V / (_| | |_| | (_) | | | | |  _ <  __/\__ \_   | || | | \__ \ |_ _
*   |___|_| |_|_| |_|\___/ \_/ \__,_|\__|_|\___/|_| |_| |_| \_\___||___(_) |___|_| |_|___/\__(_)
*
*-------------------------------------------Description----------------------------------------------------
* @file    StepperMotorMath.c
* @author  xu.dp
* @date    2025-01-14
* @version v1.0
* @brief   步进电机相关计算（单位换算）
*-------------------------------------------Histroy--------------------------------------------------------
* @history
* <author>           <time>                 <desc>
*  xu.dp            2025-01-14               v1.0   初始版本
*
*---------------------------------------------------------------------------------------------------------
 @verbatim

 @endverbatim
*********************************************************************************************************/

#include "StepperMotorMath.h"

/**
 * @brief 角度转化为弧度
 *
 * @param ang F32,角度
 * @return rad F32,弧度
 */
F32 Ang2Rad(F32 ang)
{
    return 2 * STEPPER_MOTOR_MATH_PI * ang / 360;
}

/**
 * @brief 弧度转化为角度
 *
 * @param rad F32,弧度
 * @return ang F32,角度
 */
F32 Rad2Ang(F32 rad)
{
    return 360 * rad / (2 * STEPPER_MOTOR_MATH_PI);
}

/**
 * @brief RPM(转每分钟)转化为RPS(弧度每秒)
 *
 * @param rpm F32,转速每分钟
 * @return rps F32,弧度每秒
 */
F32 RPM2RPS(F32 rpm)
{
    return 2 * rpm * STEPPER_MOTOR_MATH_PI / 60.0f;
}

/**
 * @brief RPS(弧度每秒)转化为RPM(转每分钟)
 *
 * @param rps F32,弧度每秒
 * @return rpm F32,转速每分钟
 */
F32 RPSS2RPM(F32 rps)
{
    return 60.0f * rps / (2 * STEPPER_MOTOR_MATH_PI);
}

/**
 * @brief rpm(转每分钟)转化为定时器计数值
 *
 * @param rpm F32,转每分钟
 * @param freq U32,定时器频率
 * @param spr U32,步进电机一圈步数(细分步)
 * @return cn : U32,定时器计数值
 */
U32 RPM2Cn(F32 rpm, U32 freq, U32 spr)
{
    return (U32)(60 * freq / (spr * rpm));
}

/**
 * @brief RPS(弧度每秒)转化为定时器计数值
 *
 * @param rps F32,弧度每秒
 * @param freq U32,定时器频率
 * @param spr U32,步进电机一圈步数(细分步)
 * @return cn : U32,定时器计数值
 */
U32 RPS2Cn(F32 rps, U32 freq, U32 spr)
{
    return (U32)(2 * STEPPER_MOTOR_MATH_PI * freq / (rps * spr));
}

/**
 * @brief 定时器计数值转化为rpm(圈每分钟)
 *
 * @param cn U32,定时器计数值
 * @param freq U32,定时器频率
 * @param spr U32,步进电机一圈步数(细分步)
 * @return rpm F32,转每分钟
 */
F32 Cn2RPM(U32 cn, U32 freq, U32 spr)
{
    return 60.0 * freq / (spr * cn);
}

/**
 * @brief 定时器计数值转化为rps(弧度每秒)
 *
 * @param cn U32,定时器计数值
 * @param freq U32,定时器频率
 * @param spr U32,步进电机一圈步数(细分步)
 * @return rps F32,弧度每秒
 */
F32 Cn2RPS(U32 cn, U32 freq, U32 spr)
{
    return 2 * STEPPER_MOTOR_MATH_PI * freq / (spr * cn);
}

/**
 * @brief 弧度转为步数
 *
 * @param rad F32,弧度
 * @param spr U32,步进电机一圈步数(细分步)
 * @return step U32,步数（细分步数）
 */
U32 Rad2Step(F32 rad, U32 spr)
{
    return (U32)(spr * rad / (2 * STEPPER_MOTOR_MATH_PI));
}

/**
 * @brief 步数（细分步）转弧度
 *
 * @param step U32,步数（细分步数）
 * @param spr U32,步进电机一圈步数(细分步)
 * @return rad F32,弧度
 */
F32 Step2Rad(U32 step, U32 spr)
{
    return 2 * STEPPER_MOTOR_MATH_PI * step * 1.0f / spr;
}
