/* FIT0800 vannpumpe styrt via DFRobot TB6612FNG-motorstyring (motor 1: DIR1 + PWM1) */
#ifndef PUMP_H
#define PUMP_H

#include <stdbool.h>

int pump_init(void);
void pump_set(bool on);

#endif
