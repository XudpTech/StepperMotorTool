/*****************************************************************
  Description:
  History:
      <author>      <time>         <desc>
*****************************************************************/
#ifndef __S_MOTION_EX_H
#define __S_MOTION_EX_H

#include "CommonType.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define TIMER_FREQUENCY		(10 * 1000 * 1000)

// S型加减速描述结构体（7段式）
typedef struct
{
    U32 spr;				// 电机每圈的步数（细分步数）
    U32 freq;				// 定时器频率
    F32 _th;				// 步进弧度
    U32 _curStep;			// 当前步数
    U32 _lastCn;			// 上一Cn
    U32 stepNum;		 	// 行程总步数

    F32 _vStart_rps;		// 起始速度,rad/s(RPS)
    F32 _v1_rps;			// 中间速度1,rad/s(RPS)
    F32 _v2_rps;			// 中间速度2,rad/s(RPS)
    F32 _vMax_rps;			// 最高速度,rad/s(RPS)
    F32 _vEnd_rps;			// 终点速度,rad/s(RPS)
    U32 _minCn;				// 最高转速对应的Cn

    F32 _acc1_rpss;			// 加速度1,rad/s2(rpss)
    F32 _acc2_rpss;			// 加速度2,rad/s2(rpss)
    F32 _acc3_rpss;			// 加速度3,rad/s2(rpss)
    F32 _dec1_rpss;			// 减速度1,rad/s2(rpss)
    F32 _dec2_rpss;			// 减速度2,rad/s2(rpss)
    F32 _dec3_rpss;			// 减速度3,rad/s2(rpss)

    U32 _n1_step;			// 第1段运行步数
    U32 _n2_step;			// 第2段运行步数
    U32 _n3_step;			// 第3段运行步数
    U32 _n4_step;			// 第4段运行步数
    U32 _n5_step;			// 第5段运行步数
    U32 _n6_step;			// 第6段运行步数
    U32 _n7_step;			// 第7段运行步数

    F32 _tx;				// 每段运行时间

    U32 _n1_sum_step;		// 前1段步数和
    U32 _n2_sum_step;		// 前2段步数和
    U32 _n3_sum_step;		// 前3段步数和
    U32 _n4_sum_step;		// 前4段步数和
    U32 _n5_sum_step;		// 前5段步数和
    U32 _n6_sum_step;		// 前6段步数和
    U32 _n7_sum_step;		// 前7段步数和
}SMotionExProfile;

// 初始化S型加减速
void Init_SMotionEx(SMotionExProfile *p,
                    F32 vMin_rpm,
                    F32 time,
                    U32 stepNum,
                    U32 spr,
                    U32 freq);

// 获取下一步Cn
U32 GetNextCn_SMotionEx(SMotionExProfile *p);

#ifdef __cplusplus
};
#endif
#endif
