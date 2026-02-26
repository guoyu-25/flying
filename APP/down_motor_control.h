#ifndef _DOWN_MOTOR_CONTROL_H
#define _DOWN_MOTOR_CONTROL_H

#include "CAN_receive.h"
#include "struct_typedef.h"
#include "bsp_can.h"
#include "pid.h"
#include "Encode.h"
#include "bsp_rc.h"
#include "remote_control.h"
#include "up_motor_control.h"

extern fp32 PID_move_end_out;

void down_motor_init(void);
void down_motor_control(void);
	
#endif
