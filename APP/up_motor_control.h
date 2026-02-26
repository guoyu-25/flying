#ifndef _UP_MOTOR_CONTROL_H
#define _UP_MOTOR_CONTROL_H

#include "CAN_receive.h"
#include "struct_typedef.h"
#include "bsp_can.h"
#include "pid.h"
#include "Encode.h"
#include "bsp_rc.h"
#include "remote_control.h"

extern const RC_ctrl_t *RC_Ctl;
extern pid_type_def shoot_1;
extern pid_type_def shoot_2;
extern pid_type_def lift;
extern pid_type_def lean;

//extern fp32 pid_shoot_1[3]={0.0,0.0,0.0};
//extern fp32 pid_shoot_2[3]={0.0,0.0,0.0};
void up_motor_init(void);
void up_motor_control(void);
int32_t int_to_int(int16_t x,int16_t x_min,uint16_t x_max,int32_t need_min,int32_t need_max);

extern fp32 PID_shoot1_out,PID_shoot1_end_out;
extern fp32 PID_shoot2_out,PID_shoot2_end_out;
extern fp32 PID_lean_end_out;
extern fp32 PID_lift_out,PID_lift_end_out;

#endif
