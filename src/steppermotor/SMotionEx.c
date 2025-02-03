#include <math.h>
#include "StepperMotorMath.h"
#include "SMotionEx.h"

#ifdef __TARGET_FPU_VFP
#define SQRT(x)			sqr_dsp(x)
#else
#define SQRT(x)			sqrtf(x)
#endif

// 计算Cn
static U32 CalcuCn(U32 freq, F32 acc_dec_rpss, F32 th, F32 vStart_vEnd_rps, U32 step);

#ifdef __TARGET_FPU_VFP
static F32 sqr_dsp(F32 val);
#endif

// 初始化S型加减速
void Init_SMotionEx(SMotionExProfile *p,
                    F32 vMin_rpm,
                    F32 time,
                    U32 stepNum,
                    U32 spr,
                    U32 freq)
{
    p->_vStart_rps = RPM2RPS(vMin_rpm);
    p->_vEnd_rps = p->_vStart_rps;
    p->_tx = time / 7.0f;
    p->stepNum = stepNum;
    p->spr = spr;
    p->_th = 2 * STEPPER_MOTOR_MATH_PI / p->spr;
    p->freq = freq;

    p->_lastCn = 0;
    p->_curStep = 0;

    p->_v2_rps = ((7 * p->stepNum * p->_th + p->_vStart_rps * time)/(4 * time) - 5 * p->_vStart_rps / 7) * 7 /9;
    p->_v1_rps = (2 * p->_v2_rps + 5 * p->_vStart_rps) / 7;
    p->_vMax_rps = p->_v1_rps + p->_v2_rps - p->_vStart_rps;

    p->_acc1_rpss = (p->_v1_rps - p->_vStart_rps) / p->_tx;
    p->_acc2_rpss = (p->_v2_rps - p->_v1_rps) / p->_tx;
    p->_acc3_rpss = (p->_vMax_rps - p->_v2_rps) / p->_tx;
    p->_dec1_rpss = p->_acc3_rpss;
    p->_dec2_rpss = p->_acc2_rpss;
    p->_dec3_rpss = p->_acc1_rpss;

    p->_n1_step = 0.5f * (p->_vStart_rps + p->_v1_rps) * p->_tx / p->_th;
    p->_n2_step = 0.5f * (p->_v1_rps + p->_v2_rps) * p->_tx / p->_th;
    p->_n3_step = 0.5f * (p->_v2_rps + p->_vMax_rps) * p->_tx / p->_th;
    p->_n5_step = p->_n3_step;
    p->_n6_step = p->_n2_step;
    p->_n7_step = p->_n1_step;
    p->_n4_step = p->stepNum - 2 * p->_n1_step - 2 * p->_n2_step - 2 * p->_n3_step;

    p->_n1_sum_step = p->_n1_step;
    p->_n2_sum_step = p->_n1_sum_step + p->_n2_step;
    p->_n3_sum_step = p->_n2_sum_step + p->_n3_step;
    p->_n4_sum_step = p->_n3_sum_step + p->_n4_step;
    p->_n5_sum_step = p->_n4_sum_step + p->_n5_step;
    p->_n6_sum_step = p->_n5_sum_step + p->_n6_step;
    p->_n7_sum_step = p->_n6_sum_step + p->_n7_step;
}

// 获取下一步Cn
U32 GetNextCn_SMotionEx(SMotionExProfile *p)
{
    U32 n = 0;
    if(p->_curStep < p->_n1_sum_step)
    {
        n = p->_curStep;
        p->_lastCn = CalcuCn(p->freq, p->_acc1_rpss, p->_th, p->_vStart_rps, n);
    }
    else if(p->_curStep < p->_n2_sum_step)
    {
        n = p->_curStep - p->_n1_sum_step;
        p->_lastCn = CalcuCn(p->freq, p->_acc2_rpss, p->_th, p->_v1_rps, n);
    }
    else if(p->_curStep < p->_n3_sum_step)
    {
        n = p->_curStep - p->_n2_sum_step;
        p->_lastCn = CalcuCn(p->freq, p->_acc3_rpss, p->_th, p->_v2_rps, n);
    }
    else if(p->_curStep < p->_n4_sum_step)
    {
        p->_lastCn = RPS2Cn(p->_vMax_rps, p->freq, p->spr);
    }
    else if(p->_curStep < p->_n5_sum_step)
    {
        n = p->_n5_sum_step - p->_curStep - 1;
        p->_lastCn = CalcuCn(p->freq, p->_dec1_rpss, p->_th, p->_v2_rps, n);
    }

    else if(p->_curStep < p->_n6_sum_step)
    {
        n = p->_n6_sum_step - p->_curStep - 1;
        p->_lastCn = CalcuCn(p->freq, p->_dec2_rpss, p->_th, p->_v1_rps, n);
    }

    else if(p->_curStep < p->_n7_sum_step)
    {
        n = p->_n7_sum_step - p->_curStep - 1;
        p->_lastCn = CalcuCn(p->freq, p->_dec3_rpss, p->_th, p->_vEnd_rps, n);
    }
    p->_curStep = p->_curStep + 1;
    return p->_lastCn;
}

// 计算Cn
static U32 CalcuCn(U32 freq, F32 acc_dec_rpss, F32 th, F32 vStart_vEnd_rps, U32 step)
{
    return (U32)(freq * (SQRT( 2 * acc_dec_rpss * (step + 1) * th + vStart_vEnd_rps * vStart_vEnd_rps) -
                          SQRT(2 * acc_dec_rpss * step * th +vStart_vEnd_rps * vStart_vEnd_rps)) / acc_dec_rpss);
}

#ifdef __TARGET_FPU_VFP
F32 sqr_dsp(F32 val)
{
    ASSERT(val > 0);
    if(val > 0)
    {
        return __sqrtf(val);
    }
    return 0;
}
#endif
