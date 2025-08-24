#ifndef _V2L_SHARED_H_
#define _V2L_SHARED_H_

// Data types
#ifndef DSP28_DATA_TYPES
#define DSP28_DATA_TYPES
typedef short           int16;
typedef long            int32;
typedef unsigned short  Uint16;
typedef unsigned long   Uint32;
typedef float           float32;
typedef long double     float64;
#endif

// Include libraries
#include <CLAmath.h>

#include "F2837xD_adc.h"
#include "F2837xD_epwm.h"
#include "F2837xD_EPwm_defines.h"


#include "V2L_PWM.h"
#include "LPF.h"
#include "BSF.h"

#include "V2L_Setting.h"
#include "V2L_Variables.h"
#include "PIcontroller.h"
#include "PRcontroller.h"
#include "V2L_DOB.h"
#include "Ramp.h"

// Extern shared variables
extern volatile CPU_TO_CLA CpuToCLA;
extern volatile CLA_TO_CPU ClaToCPU;

__interrupt void Cla1Task1();
__interrupt void Cla1Task2();
__interrupt void Cla1Task3();
__interrupt void Cla1Task4();
__interrupt void Cla1Task5();
__interrupt void Cla1Task6();
__interrupt void Cla1Task7();
__interrupt void Cla1Task8();

#endif /* _V2L_SHARED_H_ */
