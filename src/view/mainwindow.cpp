#include <QMessageBox>
#include "ui_mainwindow.h"
#include "CommonUtil.h"
#include "StepperMotorMath.h"
#include "mainwindow.h"

/**
 * @brief 构造函数
 * @param parent 父指针
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , __ui(new Ui::MainWindow)
{
    __ui->setupUi(this);
    __InitTCurveChartView();
    __InitSCurveChartView();

    /**
     * 信号与槽连接
     */

    /* RAD <-> ANG */
    connect(__ui->ledtRAD2ANG_RAD, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRAD2ANG_RADInput);
    connect(__ui->ledtRAD2ANG_ANG, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRAD2ANG_ANGInput);

    /* RPM <-> RPS */
    connect(__ui->ledtRPM2RPS_RPM, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPM2RPS_RPMInput);
    connect(__ui->ledtRPM2RPS_RPS, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPM2RPS_RPSInput);

    /* RAD RPS -> Step */
    connect(__ui->ledtRAD2Step_RAD, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRAD2Step_RADInput);
    connect(__ui->ledtRAD2Step_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRAD2Step_SPRInput);

    /* Step RPS -> RAD */
    connect(__ui->ledtStep2RAD_Step, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidStep2RAD_StepInput);
    connect(__ui->ledtStep2RAD_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidStep2RAD_SPRInput);

    /* RPM FERQ SPR -> CN */
    connect(__ui->ledtRPM2CN_RPM, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPM2CN_RPMInput);
    connect(__ui->ledtRPM2CN_FREQ, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPM2CN_FREQInput);
    connect(__ui->ledtRPM2CN_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPM2CN_SPRInput);

    /* CN FREQ SPR -> RPM */
    connect(__ui->ledtCN2RPM_CN, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPM_CNInput);
    connect(__ui->ledtCN2RPM_FREQ, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPM_FREQInput);
    connect(__ui->ledtCN2RPM_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPM_SPRInput);

    /* RPS FERQ SPR -> CN */
    connect(__ui->ledtRPS2CN_RPS, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPS2CN_RPSInput);
    connect(__ui->ledtRPS2CN_FREQ, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPS2CN_FREQInput);
    connect(__ui->ledtRPS2CN_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidRPS2CN_SPRInput);

    /* CN FREQ SPR -> RPS */
    connect(__ui->ledtCN2RPS_CN, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPS_CNInput);
    connect(__ui->ledtCN2RPS_FREQ, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPS_FREQInput);
    connect(__ui->ledtCN2RPS_SPR, &QLineEdit::editingFinished, this, &MainWindow::__ST_ValidCN2RPS_SPRInput);

    /* 曲线计算 */
    connect(__ui->pbtTCurveCalculate, &QPushButton::released, this, &MainWindow::__ST_OnCalculateTMotion);
    connect(__ui->pbtSCurveCalculate, &QPushButton::released, this, &MainWindow::__ST_OnCalculateSMotion);
}

/**
 * @brief 析构函数
 */
MainWindow::~MainWindow()
{
    delete __ui;
}

/**
 * @brief 槽函数:RAD2ANG RAD输入
 */
void MainWindow::__ST_ValidRAD2ANG_RADInput(void)
{
    F32 rad = 0.0f;
    QString qsRad = __ui->ledtRAD2ANG_RAD->text();
    if(__Input2F32(&rad, qsRad, "RAD须为数值类型！"))
    {
        F32 ang = Rad2Ang(rad);
        __ui->ledtRAD2ANG_ANG->setText(QString::number(ang));
    }
}

/**
 * @brief 槽函数:RAD2ANG ANG输入
 */
void MainWindow::__ST_ValidRAD2ANG_ANGInput(void)
{
    F32 ang = 0.0f;
    QString qsAng = __ui->ledtRAD2ANG_ANG->text();
    if(__Input2F32(&ang, qsAng, "ANG须为数值类型！"))
    {
        F32 rad = Ang2Rad(ang);
        __ui->ledtRAD2ANG_RAD->setText(QString::number(rad));
    }
}

/**
 * @brief 槽函数:RPM2RPS RPM输入
 */
void MainWindow::__ST_ValidRPM2RPS_RPMInput(void)
{
    F32 rpm = 0.0f;
    QString qsRPM = __ui->ledtRPM2RPS_RPM->text();
    if(__Input2F32(&rpm, qsRPM, "RPM须为数值类型！"))
    {
        F32 rps = RPM2RPS(rpm);
        __ui->ledtRPM2RPS_RPS->setText(QString::number(rps));
    }
}

/**
 * @brief 槽函数:RPM2RPS RPS输入
 */
void MainWindow::__ST_ValidRPM2RPS_RPSInput(void)
{
    F32 rps = 0.0f;
    if(__Input2F32(&rps, __ui->ledtRPM2RPS_RPS->text(), "RPS须为数值类型！"))
    {
        F32 rpm = RPSS2RPM(rps);
        __ui->ledtRPM2RPS_RPM->setText(QString::number(rpm));
    }
}

/**
 * @brief 槽函数 RAD2Step RAD输入
 */
void MainWindow::__ST_ValidRAD2Step_RADInput(void)
{
    F32 rad = 0.0f;
    if(__Input2F32(&rad, __ui->ledtRAD2Step_RAD->text(), "RAD须为数值类型！"))
    {
        U32 spr = 0;
        if(CommonUtil::Input2U32(&spr, __ui->ledtRAD2Step_SPR->text()))
        {
            U32 step = Rad2Step(rad, spr);
            __ui->ledtRAD2Step_Step->setText(QString::number(step));
        }
    }
}

/**
 * @brief 槽函数 RAD2Step SPR输入
 */
void MainWindow::__ST_ValidRAD2Step_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtRAD2Step_SPR->text(),"SPR须为正整数！"))
    {
        F32 rad = 0.0f;
        if(CommonUtil::Input2F32(&rad, __ui->ledtRAD2Step_RAD->text()))
        {
            U32 step = Rad2Step(rad, spr);
            __ui->ledtRAD2Step_Step->setText(QString::number(step));
        }
    }
}

/**
 * @brief 槽函数 Step2RAD Step输入
 */
void MainWindow::__ST_ValidStep2RAD_StepInput(void)
{
    U32 step = 0;
    if(__Input2U32(&step, __ui->ledtStep2RAD_Step->text(), "Step须为正整数！"))
    {
        U32 spr = 0;
        if(CommonUtil::Input2U32(&spr, __ui->ledtStep2RAD_SPR->text()))
        {
            F32 rad = Step2Rad(step, spr);
            __ui->ledtStep2RAD_RAD->setText(QString::number(rad));
        }
    }
}

/**
 * @brief 槽函数 Step2RAD SPR输入
 */
void MainWindow::__ST_ValidStep2RAD_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtStep2RAD_SPR->text(), "SPR须为正整数！"))
    {
        U32 step = 0;
        if(CommonUtil::Input2U32(&step, __ui->ledtStep2RAD_Step->text()))
        {
            F32 rad = Step2Rad(step, spr);
            __ui->ledtStep2RAD_RAD->setText(QString::number(rad));
        }
    }
}

/**
 * @brief 槽函数 RPM2CN RPM输入
 */
void MainWindow::__ST_ValidRPM2CN_RPMInput(void)
{
    F32 rpm = 0;
    if(__Input2F32(&rpm, __ui->ledtRPM2CN_RPM->text(), "RPM须为数值类型！"))
    {
        U32 freq = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&freq, __ui->ledtRPM2CN_FREQ->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtRPM2CN_SPR->text()))
        {
            U32 cn = RPM2Cn(rpm, freq, spr);
            __ui->ledtRPM2CN_CN->setText(QString::number(cn));
        }
    }
}

/**
 * @brief 槽函数 RPM2CN 频率输入
 */
void MainWindow::__ST_ValidRPM2CN_FREQInput(void)
{
    U32 freq = 0;
    if(__Input2U32(&freq, __ui->ledtRPM2CN_FREQ->text(), "FREQ须为正整数！"))
    {
        F32 rpm = 0;
        U32 spr = 0;
        if(CommonUtil::Input2F32(&rpm, __ui->ledtRPM2CN_RPM->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtRPM2CN_SPR->text()))
        {
            U32 cn = RPM2Cn(rpm, freq, spr);
            __ui->ledtRPM2CN_CN->setText(QString::number(cn));
        }
    }
}

/**
 * @brief 槽函数 RPM2CN SPR（一圈细分步数）输入
 */
void MainWindow::__ST_ValidRPM2CN_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtRPM2CN_SPR->text(), "SPR须为正整数！"))
    {
        F32 rpm = 0;
        U32 freq = 0;
        if(CommonUtil::Input2F32(&rpm, __ui->ledtRPM2CN_RPM->text()) &&
            CommonUtil::Input2U32(&freq, __ui->ledtRPM2CN_FREQ->text()))
        {
            U32 cn = RPM2Cn(rpm, freq, spr);
            __ui->ledtRPM2CN_CN->setText(QString::number(cn));
        }
    }
}

/**
 * @brief 槽函数 CN2RPM CN（定时器计数值）输入
 */
void MainWindow::__ST_ValidCN2RPM_CNInput(void)
{
    U32 cn = 0;
    if(__Input2U32(&cn, __ui->ledtCN2RPM_CN->text(), "CN须为正整数！"))
    {
        U32 freq = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&freq, __ui->ledtCN2RPM_FREQ->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtCN2RPM_SPR->text()))
        {
            F32 rpm = Cn2RPM(cn, freq, spr);
            __ui->ledtCN2RPM_RPM->setText(QString::number(rpm));
        }
    }
}

/**
 * @brief 槽函数 CN2RPM 定时器频率输入
 */
void MainWindow::__ST_ValidCN2RPM_FREQInput(void)
{
    U32 freq = 0;
    if(__Input2U32(&freq, __ui->ledtCN2RPM_FREQ->text(), "FREQ须为正整数！"))
    {
        U32 cn = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&cn, __ui->ledtCN2RPM_CN->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtCN2RPM_SPR->text()))
        {
            F32 rpm = Cn2RPM(cn, freq, spr);
            __ui->ledtCN2RPM_RPM->setText(QString::number(rpm));
        }
    }
}

/**
 * @brief 槽函数 CN2RPM SPR（一圈细分步数）输入
 */
void MainWindow::__ST_ValidCN2RPM_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtCN2RPM_SPR->text(), "SPR须为正整数！"))
    {
        U32 cn = 0;
        U32 freq = 0;
        if(CommonUtil::Input2U32(&cn, __ui->ledtCN2RPM_CN->text()) &&
            CommonUtil::Input2U32(&freq, __ui->ledtCN2RPM_FREQ->text()))
        {
            F32 rpm = Cn2RPM(cn, freq, spr);
            __ui->ledtCN2RPM_RPM->setText(QString::number(rpm));
        }
    }
}

/**
 * @brief 槽函数 RPS2CN RPS（弧度每秒）输入
 */
void MainWindow::__ST_ValidRPS2CN_RPSInput(void)
{
    F32 rps = 0;
    if(__Input2F32(&rps, __ui->ledtRPS2CN_RPS->text(), "RPS须为数值类型！"))
    {
        U32 freq = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&freq, __ui->ledtRPS2CN_FREQ->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtRPS2CN_SPR->text()))
        {
            U32 cn = RPS2Cn(rps, freq, spr);
            __ui->ledtRPS2CN_CN->setText(QString::number(cn));
        }
    }

}

/**
 * @brief 槽函数 RPS2CN FREQ(定时器频率)输入
 */
void MainWindow::__ST_ValidRPS2CN_FREQInput(void)
{
    U32 freq = 0;
    if(__Input2U32(&freq, __ui->ledtRPS2CN_FREQ->text(), "FREQ须为正整数！"))
    {
        F32 rps = 0;
        U32 spr = 0;
        if(CommonUtil::Input2F32(&rps, __ui->ledtRPS2CN_RPS->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtRPS2CN_SPR->text()))
        {
            U32 cn = RPS2Cn(rps, freq, spr);
            __ui->ledtRPS2CN_CN->setText(QString::number(cn));
        }
    }
}

/**
 * @brief 槽函数 RPS2CN SPR（一圈细分步数）输入
 */
void MainWindow::__ST_ValidRPS2CN_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtRPS2CN_SPR->text(), "SPR须为正整数！"))
    {
        F32 rps = 0;
        U32 freq = 0;
        if(CommonUtil::Input2F32(&rps, __ui->ledtRPS2CN_RPS->text()) &&
            CommonUtil::Input2U32(&freq, __ui->ledtRPS2CN_FREQ->text()))
        {
            U32 cn = RPS2Cn(rps, freq, spr);
            __ui->ledtRPS2CN_CN->setText(QString::number(cn));
        }
    }
}

/**
 * @brief 槽函数 CN2RPS CN（定时器计数值）输入
 */
void MainWindow::__ST_ValidCN2RPS_CNInput(void)
{
    U32 cn = 0;
    if(__Input2U32(&cn, __ui->ledtCN2RPS_CN->text(), "CN须为正整数！"))
    {
        U32 freq = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&freq, __ui->ledtCN2RPS_FREQ->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtCN2RPS_SPR->text()))
        {
            F32 rps = Cn2RPS(cn, freq, spr);
            __ui->ledtCN2RPS_RPS->setText(QString::number(rps));
        }
    }
}

/**
 * @brief 槽函数 CN2RPS 定时器频率输入
 */
void MainWindow::__ST_ValidCN2RPS_FREQInput(void)
{
    U32 freq = 0;
    if(__Input2U32(&freq, __ui->ledtCN2RPS_FREQ->text(), "FREQ须为正整数！"))
    {
        U32 cn = 0;
        U32 spr = 0;
        if(CommonUtil::Input2U32(&cn, __ui->ledtCN2RPS_CN->text()) &&
            CommonUtil::Input2U32(&spr, __ui->ledtCN2RPS_SPR->text()))
        {
            F32 rps = Cn2RPS(cn, freq, spr);
            __ui->ledtCN2RPS_RPS->setText(QString::number(rps));
        }
    }
}

/**
 * @brief CN2RPS SPR（一圈细分步数）输入
 */
void MainWindow::__ST_ValidCN2RPS_SPRInput(void)
{
    U32 spr = 0;
    if(__Input2U32(&spr, __ui->ledtCN2RPS_SPR->text(), "SPR须为正整数！"))
    {
        U32 cn = 0;
        U32 freq = 0;
        if(CommonUtil::Input2U32(&cn, __ui->ledtCN2RPS_CN->text()) &&
            CommonUtil::Input2U32(&freq, __ui->ledtCN2RPS_FREQ->text()))
        {
            F32 rps = Cn2RPS(cn, freq, spr);
            __ui->ledtCN2RPS_RPS->setText(QString::number(rps));
        }
    }
}

/**
 * @brief 槽函数 计算梯型轨迹
 */
void MainWindow::__ST_OnCalculateTMotion(void)
{
    F32 vs = 0;
    F32 ve = 0;
    F32 vm = 0;
    F32 acc = 0;
    F32 dec = 0;
    U32 step = 0;
    U32 spr = 0;
    U32 freq = 0;
    if(__Input2F32(&vs, __ui->ledtTCurveVs->text(), "Vs须为数值类型！") &&
        __Input2F32(&ve, __ui->ledtTCurveVe->text(), "Ve须为数值类型") &&
        __Input2F32(&vm, __ui->ledtTCurveVm->text(), "Vm须为数值类型") &&
        __Input2F32(&acc, __ui->ledtTCurveAcc->text(), "Acc须为数值类型") &&
        __Input2F32(&dec, __ui->ledtTCurveDec->text(), "Dec须为数值类型") &&
        __Input2U32(&step, __ui->ledtTCurveSteps->text(), "STEP须为数值类型") &&
        __Input2U32(&spr, __ui->ledtTCurveSPR->text(), "SPR须为数值类型") &&
        __Input2U32(&freq, __ui->ledtTCurveFreq->text(), "Freq须为数值类型") )
    {
        __ShowTCurve(vs, ve, vm, acc, dec, step, spr, freq);
    }
}

/**
 * @brief 槽函数 计算S型轨迹
 */
void MainWindow::__ST_OnCalculateSMotion(void)
{
    F32 vs = 0;
    F32 time = 0;
    U32 step = 0;
    U32 spr = 0;
    U32 freq = 0;
    if(__Input2F32(&vs, __ui->ledtSCurveVs->text(), "Vs须为数值类型！") &&
        __Input2F32(&time, __ui->ledtSCurveTime->text(), "Time须为数值类型") &&
        __Input2U32(&step, __ui->ledtSCurveStep->text(), "Step须为数值类型") &&
        __Input2U32(&spr, __ui->ledtSCurveSPR->text(), "SPR须为数值类型") &&
        __Input2U32(&freq, __ui->ledtSCurveFreq->text(), "Freq须为数值类型") )
    {
        __ShowSCurve(vs, time, step, spr, freq);
    }
}

/**
 * @brief 初始化梯型曲线ChartView
 */
void MainWindow::__InitTCurveChartView(void)
{
    __pChartViewTCurve = new QChartView();                              /*T-Motion Curve*/

    __pLSerTVT = new QLineSeries();
    __pLSerTVT->setName("速度/时间");
    __pAxXTT = new QValueAxis();
    __pAxXTT->setTitleText("时间(ms)");
    __pAxXTT->setTickCount(10);
    __pAxYTV = new QValueAxis();
    __pAxYTV->setTitleText("速度(rpm)");
    __pAxYTV->setTickCount(10);

    __pLSerTST = new QLineSeries();
    __pLSerTST->setName("步数/时间");
    __pAxYTS = new QValueAxis();
    __pAxYTS->setTickCount(10);
    __pAxYTS->setTitleText("步数(细分)");

    __pChartViewTCurve->chart()->addAxis(__pAxXTT, Qt::AlignBottom);
    __pChartViewTCurve->chart()->addAxis(__pAxYTV, Qt::AlignLeft);
    __pChartViewTCurve->chart()->addAxis(__pAxYTS, Qt::AlignRight);

    __pChartViewTCurve->chart()->addSeries(__pLSerTVT);
    __pLSerTVT->attachAxis(__pAxXTT);
    __pLSerTVT->attachAxis(__pAxYTV);

    __pChartViewTCurve->chart()->addSeries(__pLSerTST);
    __pLSerTST->attachAxis(__pAxXTT);
    __pLSerTST->attachAxis(__pAxYTS);

    __pChartViewTCurve->setChart(__pChartViewTCurve->chart());
    __ui->hlyTCurve->addWidget(__pChartViewTCurve);
}

/**
 * @brief 初始化S型曲线ChartView
 */
void MainWindow::__InitSCurveChartView(void)
{  
    __pChartViewSCurve = new QChartView();                              /*T-Motion Curve*/

    __pLSerSVT = new QLineSeries();
    __pLSerSVT->setName("速度/时间");
    __pAxXST = new QValueAxis();
    __pAxXST->setTitleText("时间(ms)");
    __pAxXST->setTickCount(10);
    __pAxYSV = new QValueAxis();
    __pAxYSV->setTitleText("速度(rpm)");
    __pAxYSV->setTickCount(10);

    __pLSerSST = new QLineSeries();
    __pLSerSST->setName("步数/时间");
    __pAxYSS = new QValueAxis();
    __pAxYSS->setTickCount(10);
    __pAxYSS->setTitleText("步数(细分)");

    __pChartViewSCurve->chart()->addAxis(__pAxXST, Qt::AlignBottom);
    __pChartViewSCurve->chart()->addAxis(__pAxYSV, Qt::AlignLeft);
    __pChartViewSCurve->chart()->addAxis(__pAxYSS, Qt::AlignRight);

    __pChartViewSCurve->chart()->addSeries(__pLSerSVT);
    __pLSerSVT->attachAxis(__pAxXST);
    __pLSerSVT->attachAxis(__pAxYSV);

    __pChartViewSCurve->chart()->addSeries(__pLSerSST);
    __pLSerSST->attachAxis(__pAxXST);
    __pLSerSST->attachAxis(__pAxYSS);

    __pChartViewSCurve->setChart(__pChartViewSCurve->chart());
    __ui->hlySCurve->addWidget(__pChartViewSCurve);
}

/**
 * @brief 显示梯型曲线
 * @param vs 起始速度
 * @param ve 终点速度
 * @param vm 最大转速
 * @param acc 加速度
 * @param dec 减速度
 * @param step 总步数
 * @param spr 一圈细分步数
 * @param freq 定时器频率
 */
void MainWindow::__ShowTCurve(F32 vs, F32 ve, F32 vm, F32 acc, F32 dec, U32 step, U32 spr, U32 freq)
{
    __pLSerTVT->clear();
    __pLSerTST->clear();
    __pAxYTS->setRange(0, step + 1);

    U32 totalTime = 0;
    U32 cn = 0;
    Init_Trapzeoid(&__tMotion, acc, dec, vs, vm, ve, step, spr, freq);
    __pAxYTV->setRange(RPSS2RPM(__tMotion._vStart_rps)- 1, RPSS2RPM(__tMotion._vMax_rps)+1);
    for(U32 i = 0; i < step; i++)
    {
        cn = GetNextCn_Trapzeoid(&__tMotion);

        /* X轴毫秒，Y轴RPM */
        __pLSerTVT->append(QPointF(1000.0f * (totalTime + cn / 2) / freq, Cn2RPM(cn, freq, spr)));

        /* X轴毫秒，Y轴步数 */
        __pLSerTST->append(QPointF(1000.0f * (totalTime + cn / 2) / freq, i));
        totalTime += cn;
    }
    __pAxXTT->setRange(0, 1000.0f * totalTime / freq);
    __ui->ledtTCurveRunningTime->setText(QString::number(1000.0f * totalTime / freq));
}

/**
     * @brief 显示S型曲线
     * @param vs 起始速度
     * @param vm 最大转速
     * @param step 总步数
     * @param spr 一圈细分步数
     * @param freq 定时器频率
     */
void MainWindow::__ShowSCurve(F32 vs, F32 time, U32 step, U32 spr, U32 freq)
{
    __pLSerSVT->clear();
    __pLSerSST->clear();
    __pAxYSS->setRange(0, step + 1);

    U32 totalTime = 0;
    U32 cn = 0;
    Init_SMotionEx(&__sMotion, vs, time, step, spr, freq);
    __pAxYSV->setRange(vs - 1, RPSS2RPM(__sMotion._vMax_rps) + 1);

    for(U32 i = 0; i < step; i++)
    {
        cn = GetNextCn_SMotionEx(&__sMotion);

        /* X轴毫秒，Y轴RPM */
        __pLSerSVT->append(QPointF(1000.0f * (totalTime + cn / 2) / freq, Cn2RPM(cn, freq, spr)));

        /* X轴毫秒，Y轴步数 */
        __pLSerSST->append(QPointF(1000.0f * (totalTime + cn / 2) / freq, i));
        totalTime += cn;
    }

    /* 显示曲线计算结果 */
    __pAxXST->setRange(0, 1000.0f * totalTime / freq);
    __ui->ledtSCurveRunningTime->setText(QString::number(1000.0f * totalTime / freq));
    __ui->ledtSCurveVm->setText(QString::number(RPSS2RPM(__sMotion._vMax_rps)));
    __ui->ledtSCurveAcc1->setText(QString::number(__sMotion._acc1_rpss));
    __ui->ledtSCurveAcc2->setText(QString::number(__sMotion._acc2_rpss));
    __ui->ledtSCurveAcc3->setText(QString::number(__sMotion._acc3_rpss));
}

/**
 * @brief 输入字符串转F32
 * @param pValue 转换结果指针
 * @param input 输入QString
 * @param errorMsg 报错信息
 * @return true:转换成功；false:转换失败
 */
bool MainWindow::__Input2F32(F32* fValue, const QString &input, const QString& errorMsg)
{
    bool ret = CommonUtil::Input2F32(fValue, input);
    if(!ret)
    {
        QMessageBox::critical(this, "错误", errorMsg);
    }
    return ret;
}

/**
 * @brief MainWindow::输入字符串转U32
 * @param pValue 转换结果指针
 * @param input 输入字符串
 * @param errorMsg 报错提示字符串
 * @return true:转换成功；false:转换失败
 */
bool MainWindow::__Input2U32(U32* pValue, const QString &input, const QString& errorMsg)
{
    bool ret = CommonUtil::Input2U32(pValue, input);
    if(!ret)
    {
       QMessageBox::critical(this, "错误", errorMsg);
    }
    return ret;
}
