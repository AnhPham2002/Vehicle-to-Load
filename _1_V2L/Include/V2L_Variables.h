#ifndef _V2L_VARIABLES_H_
#define _V2L_VARIABLES_H_

#include "stdint.h"
#include "V2L_Setting.h"

typedef struct
{
    int FLTHS1;
    int FLTLS1;
    int FLTHS2;
    int FLTLS2;
    int FLTHS3;
    int FLTLS3;
    int FLTHS4;
    int FLTLS4;
    int FLTHS5;
    int FLTLS5;
} FLT_DR;
typedef struct
{
    int RST1;
    int RST2;
    int RST3;
    int RST4;
    int RST5;
} RST_DR;
typedef struct
{
    FLT_DR FLTS;
    RST_DR RSTS;
} DRIVER;
typedef struct
{
    short START_DCDC;
    short START_DCAC;
} START;

typedef struct
{
    float iLb1;
    float iLb2;
    float iDC;
    float vDC;
    float iLx;
    float vC1;
    float vC2;
    float iLA;
    float vAN;
    float iLB;
    float vBN;
} ADC_OFFSET;
typedef struct
{
    float iLb1;
    float iLb2;
    float iDC;
    float vDC;
    float iLx;
    float vC1;
    float vC2;
    float iLA;
    float vAN;
    float iLB;
    float vBN;
} ADC_GAIN;

typedef struct
{
    float PI_Kp_iLb1;
    float PI_Ki_iLb1;
    float PI_Kp_iLb2;
    float PI_Ki_iLb2;
    float PI_Kp_iDC;
    float PI_Ki_iDC;
    float PI_Kp_vDC;
    float PI_Ki_vDC;
    float PI_Kp_iLx;
    float PI_Ki_iLx;
    float PI_Kp_vCx;
    float PI_Ki_vCx;
    float PR_Kp_iLA;
    float PR_Kr_iLA;
    float PR_Kp_vAN;
    float PR_Kr_vAN;
    float PR_Kp_iLB;
    float PR_Kr_iLB;
    float PR_Kp_vBN;
    float PR_Kr_vBN;
} CONTROLLER_PARAMETER;

typedef struct
{
    float iLb1;
    float iLb2;
    float iDC;
    float vDC;
    float iLx;
    float vC1;
    float vC2;
    float iLA;
    float vAN;
    float iLB;
    float vBN;
} ADC_VALUE;

typedef struct
{
    float duty1;
    float duty2;
    float duty3;
    float duty4;
    float duty5;
} MEASUREMENT_VALUE;

typedef struct
{
    float iLb12;
    float iDC;
    float iLx;
    float iLA;
    float iLB;
} CURRENT_REFERENCE;

typedef struct
{
    float phaseA;
    float phaseB;
} DOB_VALUE;

typedef struct
{
    ADC_VALUE ADC_CPU;
    CURRENT_REFERENCE CUR_REF_CPU;
    DOB_VALUE DOB_CPU;
    MEASUREMENT_VALUE MEASUARE_CPU;
} CLA_TO_CPU;

typedef struct
{
    START STARTS;
    short CLA_Enable;
    short DOB_Enable;

    unsigned long Fsw_DC;
    float Duty_DC;
    float Duty_BC;
    float ThetaValue;
    float VDC_Ref;
    float VAC_Ref;
} CPU_TO_CLA;

#endif /* _V2L_VARIABLES_H_ */
