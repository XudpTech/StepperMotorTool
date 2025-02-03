#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "TrapezoidMotion.h"
#include "SMotionEx.h"
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QValueAxis>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父指针
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~MainWindow();

private slots:

    /**
     * @brief 槽函数:RAD2ANG RAD输入
     */
    void __ST_ValidRAD2ANG_RADInput(void);

    /**
     * @brief 槽函数:RAD2ANG ANG输入
     */
    void __ST_ValidRAD2ANG_ANGInput(void);

    /**
     * @brief 槽函数:RPM2RPS RPM输入
     */
    void __ST_ValidRPM2RPS_RPMInput(void);

    /**
     * @brief 槽函数:RPM2RPS RPS输入
     */
    void __ST_ValidRPM2RPS_RPSInput(void);

    /**
     * @brief 槽函数 RAD2Step RAD输入
     */
    void __ST_ValidRAD2Step_RADInput(void);

    /**
     * @brief 槽函数 RAD2Step SPR输入
     */
    void __ST_ValidRAD2Step_SPRInput(void);

    /**
     * @brief 槽函数 Step2RAD Step输入
     */
    void __ST_ValidStep2RAD_StepInput(void);

    /**
     * @brief 槽函数 Step2RAD SPR输入
     */
    void __ST_ValidStep2RAD_SPRInput(void);

    /**
     * 槽函数 RPM2CN RPM输入
     */
    void __ST_ValidRPM2CN_RPMInput(void);

    /**
     * @brief 槽函数 RPM2CN FREQ输入
     */
    void __ST_ValidRPM2CN_FREQInput(void);

    /**
     * @brief 槽函数 RPM2CN SPR（一圈细分步数）输入
     */
    void __ST_ValidRPM2CN_SPRInput(void);

    /**
     * @brief 槽函数 CN2RPM CN（定时器计数值）输入
     */
    void __ST_ValidCN2RPM_CNInput(void);

    /**
     * @brief 槽函数 CN2RPM 定时器频率输入
     */
    void __ST_ValidCN2RPM_FREQInput(void);

    /**
     * @brief 槽函数 CN2RPM SPR（一圈细分步数）输入
     */
    void __ST_ValidCN2RPM_SPRInput(void);


    /**
     * @brief 槽函数 RPS2CN RPS（弧度每秒）输入
     */
    void __ST_ValidRPS2CN_RPSInput(void);

    /**
     * @brief 槽函数 RPS2CN FREQ(定时器频率)输入
     */
    void __ST_ValidRPS2CN_FREQInput(void);

    /**
     * @brief 槽函数 RPS2CN SPR（一圈细分步数）输入
     */
    void __ST_ValidRPS2CN_SPRInput(void);

    /**
     * @brief 槽函数 CN2RPS CN（定时器计数值）输入
     */
    void __ST_ValidCN2RPS_CNInput(void);

    /**
     * @brief 槽函数 CN2RPS 定时器频率输入
     */
    void __ST_ValidCN2RPS_FREQInput(void);

    /**
     * @brief CN2RPS SPR（一圈细分步数）输入
     */
    void __ST_ValidCN2RPS_SPRInput(void);

    /**
     * @brief 槽函数 计算梯型轨迹
     */
    void __ST_OnCalculateTMotion(void);

    /**
     * @brief 槽函数 计算S型轨迹
     */
    void __ST_OnCalculateSMotion(void);
private:

    /**
     * @brief 初始化梯型曲线ChartView
     */
    void __InitTCurveChartView(void);

    /**
     * @brief 初始化S型曲线ChartView
     */
    void __InitSCurveChartView(void);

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
    void __ShowTCurve(F32 vs, F32 ve, F32 vm, F32 acc, F32 dec, U32 step, U32 spr, U32 freq);

    /**
     * @brief 显示S型曲线
     * @param vs 起始速度
     * @param time 运行时间
     * @param step 总步数
     * @param spr 一圈细分步数
     * @param freq 定时器频率
     */
    void __ShowSCurve(F32 vs, F32 time, U32 step, U32 spr, U32 freq);

    /**
     * @brief 输入字符串转F32
     * @param pValue 转换结果指针
     * @param input 输入QString
     * @param errorMsg 报错信息
     * @return true:转换成功；false:转换失败
     */
    bool __Input2F32(F32* pValue, const QString &input, const QString& errorMsg);

    /**
     * @brief MainWindow::输入字符串转U32
     * @param pValue 转换结果指针
     * @param input 输入字符串
     * @param errorMsg 报错提示字符串
     * @return true:转换成功；false:转换失败
     */
    bool __Input2U32(U32* pValue, const QString &input, const QString& errorMsg);

private:

    TrapezoidMotionProfile  __tMotion;                                  /* 梯型轨迹 */
    SMotionExProfile        __sMotion;                                  /* S型轨迹 */

    Ui::MainWindow  *__ui;                                              /* ui控件 */

    /* 梯型曲线 */
    QChartView      *__pChartViewTCurve;                                /* 梯型轨迹ChartView */
    QLineSeries     *__pLSerTVT;                                        /* 梯型轨迹 速度/时间 曲线 */
    QLineSeries     *__pLSerTST;                                        /* 梯形轨迹 步数/时间曲线 */
    QValueAxis      *__pAxXTT;                                          /* 梯形轨迹ChartView X轴 */
    QValueAxis      *__pAxYTV;                                          /* 梯形轨迹ChartView 速度Y轴 */
    QValueAxis      *__pAxYTS;                                          /* 梯形轨迹ChartView 步数Y轴 */

    /* S型曲线 */
    QChartView      *__pChartViewSCurve;                                /* S型轨迹ChartView */
    QLineSeries     *__pLSerSVT;                                        /* S型轨迹 速度/时间 曲线 */
    QLineSeries     *__pLSerSST;                                        /* S形轨迹 步数/时间曲线 */
    QValueAxis      *__pAxXST;                                          /* S形轨迹ChartView X轴 */
    QValueAxis      *__pAxYSV;                                          /* S形轨迹ChartView 速度Y轴 */
    QValueAxis      *__pAxYSS;                                          /* S形轨迹ChartView 步数Y轴 */
};
#endif // MAINWINDOW_H
