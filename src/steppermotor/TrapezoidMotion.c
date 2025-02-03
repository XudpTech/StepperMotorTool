#include <math.h>
#include "StepperMotorMath.h"
#include "TrapezoidMotion.h"

#ifdef __TARGET_FPU_VFP
#define SQRT(x)			sqr_dsp(x)
#else
#define SQRT(x)			sqrtf(x)
#endif

// 计算Cn
static U32 CalcuCn(U32 freq, F32 acc_dec_rpss, F32 th, F32 vStart_vEnd_rps, U32 step);

// 计算完整加减速所需最小步数
static U32 CalcuMinStep(F32 acc_rpss, F32 dec_rpss, F32 vStart_rps, F32 vMax_rps, F32 vEnd_rps, F32 th);

#ifdef __TARGET_FPU_VFP
static F32 sqr_dsp(F32 val);
#endif

// 初始化梯型加减速
void Init_Trapzeoid(TrapezoidMotionProfile *p,
                    F32 acc_rpss,
                    F32 dec_rpss,
                    F32 vStart_rpm,
                    F32 vMax_rpm,
                    F32 vEnd_rpm,
                    U32 stepNum,
                    U32 spr,
                    U32 freq)
{
    U32 minStep = 0;
    p->acc_rpss = acc_rpss;
    p->dec_rpss = dec_rpss;
    p->stepNum = stepNum;
    p->spr = spr;
    p->freq = freq;

    p->_curStep = 0;
    p->_lastCn = 0;
    p->_status = eTrapezoidAcc;
    p->_vStart_rps = RPM2RPS(vStart_rpm);
    p->_vMax_rps = RPM2RPS(vMax_rpm);
    p->_vEnd_rps = RPM2RPS(vEnd_rpm);
    p->_th = 2 * STEPPER_MOTOR_MATH_PI / p->spr;

    // 完成完整的加减速过程所需的最小步数
    minStep = CalcuMinStep(p->acc_rpss, p->dec_rpss, p->_vStart_rps, p->_vMax_rps, p->_vEnd_rps, p->_th);

    if(p->stepNum > minStep)
    {
        // 在总行程下能完成完整的加减速
        p->_isTrapComplete = TRUE;
    }
    else
    {
        // 整个行程中无法完成预设的VMax加减速，重新计算实际的Vmax
        p->_isTrapComplete = FALSE;
        p->_vMax_rps = SQRT((2 * p->acc_rpss * p->dec_rpss * p->stepNum * p->_th + p->dec_rpss * p->_vStart_rps * p->_vStart_rps + p->acc_rpss * p->_vEnd_rps * p->_vEnd_rps) /
                            (p->acc_rpss + p->dec_rpss));
    }

    // 最大速度对应的Cn
    p->_minCn = RPS2Cn(p->_vMax_rps, p->freq, p->spr);

    // 减速所需步数
    p->_decStepNum = (U32)((p->_vMax_rps * p->_vMax_rps - p->_vEnd_rps * p->_vEnd_rps) /
                            (2 * p->dec_rpss * p->_th));
}

// 获取下一步Cn
U32 GetNextCn_Trapzeoid(TrapezoidMotionProfile *p)
{
    if(p->_curStep >= p->stepNum)
    {
        p->_curStep ++;
    }
    else
    {
        if(p->_status == eTrapezoidAcc)
        {
            p->_lastCn = CalcuCn(p->freq, p->acc_rpss, p->_th, p->_vStart_rps, p->_curStep);
            if(p->_lastCn <= p->_minCn)
            {
                p->_lastCn = p->_minCn;
                if(p->_isTrapComplete)
                {
                    p->_status = eTrapezoidCon;
                }
                else
                {
                    p->_status = eTrapezoidDec;
                }
            }
            p->_curStep ++;
        }
        else if(p->_status == eTrapezoidCon)
        {
            p->_curStep ++;
            if(p->_curStep >= p->stepNum - p->_decStepNum)
            {
                p->_status = eTrapezoidDec;
            }
        }
        else
        {
            p->_lastCn = CalcuCn(p->freq, p->dec_rpss, p->_th, p->_vEnd_rps, p->stepNum - p->_curStep - 1);
            p->_curStep ++;
        }
    }
    return p->_lastCn;
}


// 计算Cn
static U32 CalcuCn(U32 freq, F32 acc_dec_rpss, F32 th, F32 vStart_vEnd_rps, U32 step)
{
    return (U32)(freq * (SQRT( 2 * acc_dec_rpss * (step + 1) * th + vStart_vEnd_rps * vStart_vEnd_rps) -
                          SQRT(2 * acc_dec_rpss * step * th +vStart_vEnd_rps * vStart_vEnd_rps)) / acc_dec_rpss);
}

// 计算完整加减速所需最小步数
static U32 CalcuMinStep(F32 acc_rpss, F32 dec_rpss, F32 vStart_rps, F32 vMax_rps, F32 vEnd_rps, F32 th)
{
    return (U32)(((acc_rpss + dec_rpss) * vMax_rps * vMax_rps - dec_rpss * vStart_rps * vStart_rps - acc_rpss * vEnd_rps * vEnd_rps) /
                  (2 * acc_rpss * dec_rpss * th));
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

