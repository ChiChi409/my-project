#ifndef __PID_H
#define __PID_H

typedef struct {
	float target;
	float actual;
	float out;

	float kp;
	float ki;
	float kd;

	float error0;
	float error1;
	float error2;
	float errorint;

	float errorintmax;
	float errorintmin;

	float outmax;
	float outmin;

	float outoffset;

} pid_t;

void pid_position_init(pid_t *p);
void pid_position_update(pid_t *p);
void pid_incremental_init(pid_t *p);
void pid_incremental_update(pid_t *p);

#endif
