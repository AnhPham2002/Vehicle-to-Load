#ifndef _V2L_MAIN_H_
#define _V2L_MAIN_H_

#include "ADC_Conf.h"
#include "PWM_Conf.h"
#include "DAC_Conf.h"
#include "GPIO_Init.h"

#include "F2837xD_device.h"
#include "F2837xD_Cla_defines.h"
#include "F2837xD_EPwm_defines.h"
#include "F2837xD_Pie_defines.h"

#include "gpio.h"
#include "F28x_Project.h"
#include "math.h"
#include "V2L_Shared.h"

// Interrupts
__interrupt void epwm_isr(void);

// Function Prototypes
void DeviceInit(void);
void CLA_Init(void);
void PieCntlInit(void);
void PieVectTableInit(void);

START STARTS;
DRIVER DRS;

#define Theta_Sample_Number 1000
#define Signal_Sample_Number 2000

float Theta_step = 1.0 / Theta_Sample_Number;
int16_t Theta_index = 0;
int16_t Signal_Read_index = 0;

float Signal_Read[Signal_Sample_Number];

int Signal_Channel = 0;
int index_stats = 0;

#endif /* _V2L_MAIN_H_ */
