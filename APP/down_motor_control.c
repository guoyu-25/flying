#include "down_motor_control.h"
#define remote_ch_max 660 //
#define remote_ch_min -660 //
#define move_max 800  //
#define move_min -800 //


pid_type_def move_1,move_2;

int32_t ecd_6020=4783;

fp32 pid_move[3]={2.2,0.0,0.1};

const  motor_measure_t *move_data;

fp32 PID_move_out,PID_move_end_out;

void down_motor_init(void)
{
	PID_init(&move_1 ,PID_POSITION ,pid_move ,16000, 2000);
	PID_init(&move_2 ,PID_POSITION ,pid_move ,16000, 2000);
	move_data = get_chassis_motor_measure_point(8);
}

void down_motor_control(void)
{
	//move  ID:4
	if( ecd_6020>=5770)
		ecd_6020=5600;
	if(ecd_6020 <=3481)
		ecd_6020=3400;
	PID_move_out=PID_calc(&move_1 ,move_data->ecd, ecd_6020);
	PID_move_end_out=PID_calc(&move_2 ,move_data->speed_rpm,PID_move_out);

}
