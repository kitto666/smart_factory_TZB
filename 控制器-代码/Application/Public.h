#ifndef _PUBLIC_H
#define _PUBLIC_H

extern void DoEvent(void);
//void __irq  IRQ_MsTimer(void);
//void __irq  IRQ_FreqCapture(void);

void SaveToEeprom(void);
void SaveToEepromOnTiming(void);

//读取/设置电机状态
#define GetMotorStatus(ignore) (Ram.Status.b.motor_status)
#define SetMotorStatus(status) (Ram.Status.b.motor_status=(status))

//读取/设置装置运行状态 调试态/运行态
#define GetDeviceRunStatus(ignore) (Ram.Status.b.run_status)
#define SetDeviceRunStatus(status) (Ram.Status.b.run_status=(status))

//读取/设置装置运行状态切换标志
#define GetDeviceStatusChange(ignore) (Ram.DeviceStatusChange)
#define SetDeviceStatusChange(flag) (Ram.DeviceStatusChange=(flag))

#endif

/*End of public.h ------------------------------------------------------------------------------------*/

