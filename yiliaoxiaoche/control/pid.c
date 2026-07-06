#include "main.h"
#include "pid.h"

void pid_position_init(pid_t *p)
{
	p->target = 0;
	p->actual = 0;
	p->out = 0;
	p->error0 = 0;
	p->error1 = 0;
	p->errorint = 0;
}

void pid_position_update(pid_t *p)
{
	p->error1 = p->error0;
	p->error0 = p->target - p->actual;

	if (p->ki != 0)
	{
		p->errorint += p->error0;

		if (p->errorint > p->errorintmax) {p->errorint = p->errorintmax;}
		if (p->errorint < p->errorintmin) {p->errorint = p->errorintmin;}
	}
	else
	{
		p->errorint = 0;
	}

	p->out = p->kp * p->error0
		    + p->ki * p->errorint
		    + p->kd * (p->error0 - p->error1);

	if (p->out > 0 ) {p->out += p->outoffset;}
	if (p->out < 0 ) {p->out -= p->outoffset;}

	if (p->out > p->outmax) {p->out = p->outmax;}
	if (p->out < p->outmin) {p->out = p->outmin;}
}

void pid_incremental_init(pid_t *p)
{
	p->target = 0;
	p->actual = 0;
	p->out = 0;
	p->error0 = 0;
	p->error1 = 0;
	p->error2 = 0;
}

void pid_incremental_update(pid_t *p)
{
	p->error2 = p->error1;
	p->error1 = p->error0;
	p->error0 = p->target - p->actual;

	p->out += p->kp * (p->error0 - p->error1)
	        + p->ki * p->error0
	        + p->kd * (p->error0 - 2 * p->error1 + p->error2);

	if (p->out > p->outmax) {p->out = p->outmax;}
	if (p->out < p->outmin) {p->out = p->outmin;}
}
