#ifndef _ADC_CONF_H_
#define _ADC_CONF_H_

#include "F2837xD_device.h"
#include "F2837xD_Examples.h"

void AdcSetMode(Uint16 adc, Uint16 resolution, Uint16 signalmode);
void CalAdcINL(Uint16 adc);

void ADCA_Init();
void ADCB_Init();
void ADCC_Init();
void ADCD_Init();

#endif /* _ADC_CONF_H_ */
