/*****************************************************************
  Description:
  History:
      <author>      <time>         <desc>
*****************************************************************/
#ifndef __TRAPEZOID_MOTION_H
#define __TRAPEZOID_MOTION_H

#include "CommonType.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define TIMER_FREQUENCY		(10 * 1000 * 1000)

// 梯型运动状态
enum TrapezoidStatus
{
    eTrapezoidAcc,
    eTrapezoidCon,
    eTrapezoidDec
};

// 梯型描述结构体
typedef struct
{
    U32 spr;				// 电机每圈的步数（细分步数）
    U32 freq;				// 定时器频率
    F32 acc_rpss;			// 加速度,rad/s2(rpss)
    F32 dec_rpss;			// 减速度,rad/s2(rpss)
    U32 stepNum;		 	// 总运行步数
    F32 _th;				// 步进弧度
    F32 _vStart_rps;		// 起始速度,rad/s(RPS)
    F32 _vMax_rps;			// 最高速度,rad/s(RPM)
    F32 _vEnd_rps;			// 终点速度,rad/s(RPM)    
    U32 _decStepNum;		// 减速所需步数
    U32 _minCn;				// 最高转速对应的Cn(注：最高转速不一定是vMax_rpm)
    U32 _curStep;			// 当前运行步数
    U32 _lastCn;			// 前一Cn
    BOOL _isTrapComplete;	// 能否在给定的总运行步数(stepNum)下完成完整的加减速过程
    enum TrapezoidStatus _status;	// 运行状态（加速，匀速，减速）
}TrapezoidMotionProfile;

// 初始化
void Init_Trapzeoid(TrapezoidMotionProfile *p,
                    F32 acc_rpss,
                    F32 dec_rpss,
                    F32 vStart_rpm,
                    F32 vMax_rpm,
                    F32 vEnd_rpm,
                    U32 stepNum,
                    U32 spr,
                    U32 freq);

// 获取下一步Cn
U32 GetNextCn_Trapzeoid(TrapezoidMotionProfile *p);
#ifdef __cplusplus
};
#endif
#endif
