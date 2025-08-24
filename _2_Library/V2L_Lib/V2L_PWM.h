#ifndef _V2L_PWM_H_
#define _V2L_PWM_H_

typedef struct
{
    unsigned long Fsw_DC;
    float Duty_DC1;
    float Duty_DC2;
    float Duty_BC;
    float Duty_A;
    float Duty_B;
} V2L_PWM;

#define V2L_PWM_MACRO(v)\
        EPwm1Regs.TBPRD = (Uint16)((50000000.0 / v.Fsw_DC)+0.5);\
        EPwm2Regs.TBPRD = EPwm1Regs.TBPRD;\
        EPwm2Regs.TBPHS.bit.TBPHS = EPwm2Regs.TBPRD;\
        EPwm1Regs.CMPA.bit.CMPA = (Uint16)((1 - v.Duty_DC1) * EPwm1Regs.TBPRD);\
        EPwm2Regs.CMPA.bit.CMPA = (Uint16)((1 - v.Duty_DC2) * EPwm2Regs.TBPRD);\
        EPwm3Regs.CMPA.bit.CMPA = (Uint16)((1 - v.Duty_BC) * EPwm3Regs.TBPRD);\
        EPwm4Regs.CMPA.bit.CMPA = (Uint16)((1 - v.Duty_A) * EPwm4Regs.TBPRD);\
        EPwm5Regs.CMPA.bit.CMPA = (Uint16)((1 - v.Duty_B) * EPwm5Regs.TBPRD);

#endif /* _V2L_PWM_H_ */
