#include "up_motor_control.h"


#define lean_max 4000  //
#define lean_min -4000 //
#define remote_ch_max 660 //
#define remote_ch_min -660 //
//#define lift_max 6382 //


const RC_ctrl_t *RC_Ctl;
int32_t  shoot1,shoot2;

pid_type_def shoot_1_1;
pid_type_def shoot_1_2;
pid_type_def shoot_2_1;
pid_type_def shoot_2_2;
pid_type_def lean;
pid_type_def lift; 

fp32 pid_shoot_1[3]={100,0,20};
fp32 pid_shoot_2[3]={100,0,20};
fp32 pid_lean[3]={2.0,0.0,0.1};
fp32 pid_lift[3]={2.0,0.0,0.1};

const  motor_measure_t *shoot_1_data;
const  motor_measure_t *shoot_2_data;
const  motor_measure_t *lean_data;
const  motor_measure_t *lift_data;

fp32 PID_shoot1_out,PID_shoot1_end_out;
fp32 PID_shoot2_out,PID_shoot2_end_out;
fp32 PID_lean_end_out;
fp32 PID_lift_out,PID_lift_end_out;

void up_motor_init(void)
{
	PID_init(&shoot_1_1 ,PID_POSITION ,pid_shoot_1 ,16000, 2000);
	PID_init(&shoot_1_2 ,PID_POSITION ,pid_shoot_1 ,16000, 2000);
	PID_init(&shoot_2_1, PID_POSITION, pid_shoot_2, 16000, 2000);
	PID_init(&shoot_2_2, PID_POSITION, pid_shoot_2, 16000, 2000);
	PID_init(&lean, PID_POSITION, pid_lean, 16000, 2000);
	PID_init(&lift, PID_POSITION, pid_lift, 16000, 2000);
	
	shoot_1_data = get_chassis_motor_measure_point(0);
	shoot_2_data = get_chassis_motor_measure_point(1);
	lean_data    = get_chassis_motor_measure_point(2);
	lift_data    = get_chassis_motor_measure_point(3);
	
}	

void up_motor_control(void)
{
	//shoot_1  ID:1
//  if(RC_Ctl->rc.s[1] == 1)
// {
//	shoot1=0;
//	PID_shoot1_out=PID_calc(&shoot_1 ,shoot_1_data->speed_rpm ,shoot1);
//	PID_shoot1_end_out=PID_calc(&shoot_1 ,shoot_1_data->speed_rpm, PID_shoot1_out);
// }	
//  if(RC_Ctl->rc.s[1] == 3)
//  {
//	shoot1=-4000;
//	PID_shoot1_out=PID_calc(&shoot_1 ,shoot_1_data->speed_rpm ,shoot1);
//	PID_shoot1_end_out=PID_calc(&shoot_1 ,shoot_1_data->speed_rpm, PID_shoot1_out);
//  }	  
	
	if(RC_Ctl->rc.s[1] == 1)
		shoot1=0;
	if(RC_Ctl->rc.s[1] == 3)
		shoot1 =-4000;
	
	if(RC_Ctl->rc.s[1] == 1)
		shoot2=0;
	if(RC_Ctl->rc.s[1] == 3)
		shoot2 =4000;
	//
//	PID_shoot1_out=PID_calc(&shoot_1_1 ,shoot_1_data->speed_rpm ,shoot1);
//	PID_shoot1_end_out=PID_calc(&shoot_1_2 ,shoot_1_data->speed_rpm, PID_shoot1_out);
//	
//	PID_shoot2_out=PID_calc(&shoot_2_1 ,shoot_2_data->speed_rpm ,shoot2);
//	PID_shoot2_end_out=PID_calc(&shoot_2_2 ,shoot_2_data->speed_rpm, PID_shoot2_out);
	
	PID_shoot1_end_out=PID_calc(&shoot_1_2 ,shoot_1_data->speed_rpm, shoot1);
	PID_shoot2_end_out=PID_calc(&shoot_2_2 ,shoot_2_data->speed_rpm, shoot2);
	
	//
	//shoot_2  ID:2
//  if(RC_Ctl->rc.s[1] == 1)
//  {
//	shoot2=0;
//	PID_shoot2_out=PID_calc(&shoot_2  ,shoot_2_data->speed_rpm ,shoot2);
//	PID_shoot2_end_out=PID_calc(&shoot_2 ,shoot_2_data->speed_rpm, PID_shoot2_out);
//  }
//  if(RC_Ctl->rc.s[1] == 3)
//  {
//	shoot2=4000; 
//	//PID_shoot2_end_out=1000;
//	PID_shoot2_out=PID_calc(&shoot_2 ,shoot_2_data->speed_rpm ,shoot2);
//	PID_shoot2_end_out=PID_calc(&shoot_2 ,shoot_2_data->speed_rpm, PID_shoot2_out);
//  }	  
	//lean  ID:3
	PID_lean_end_out=PID_calc(&lean ,lean_data->speed_rpm,int_to_int(RC_Ctl->rc .ch[3],remote_ch_min,remote_ch_max,lean_min,lean_max));
	//lift  ID:4
	//PID_lift_out=PID_calc(&lift, Encoder_error(lift_data->ecd), shoot_1_data->speed_rpm,int_to_int(RC_Ctl.rc .ch1,remote_ch_min,remote_ch_max,lean_min,lean_max));
	//PID_lift_end_out=PID_calc(&lift, lift_data->speed_rpm , PID_lift_out);
	PID_lift_end_out=PID_calc(&lift ,lift_data->speed_rpm,int_to_int(RC_Ctl->rc .ch[1],remote_ch_min,remote_ch_max,lean_min,lean_max));
	
    
}	

int32_t int_to_int(int16_t x,int16_t x_min,uint16_t x_max,int32_t need_min,int32_t need_max)
{
	float back1=(float) x/ x_max;
	int32_t last_return=(int)(back1*need_max);
	return (last_return);
}

