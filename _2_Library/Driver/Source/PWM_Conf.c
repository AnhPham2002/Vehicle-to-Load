#include <PWM_Conf.h>

void PWM_Conf(void)
{
    EALLOW;

    ClkCfgRegs.PERCLKDIVSEL.bit.EPWMCLKDIV = 0x1;           // EPWM Clock 100MHz

    // Turn on module clock ePWM
    CpuSysRegs.PCLKCR2.bit.EPWM1 = 1;
    CpuSysRegs.PCLKCR2.bit.EPWM2 = 1;
    CpuSysRegs.PCLKCR2.bit.EPWM3 = 1;
    CpuSysRegs.PCLKCR2.bit.EPWM4 = 1;
    CpuSysRegs.PCLKCR2.bit.EPWM5 = 1;
//    CpuSysRegs.PCLKCR2.bit.EPWM6 = 1;

    CpuSysRegs.PCLKCR0.bit.TBCLKSYNC = 0;       // Disable the time-base clock (Synchronization)

    // PWM1A & PWM1B
    /* Time-Base Control (TBCTL) */
    EPwm1Regs.TBCTL.bit.FREE_SOFT = 0x0;
    EPwm1Regs.TBCTL.bit.PHSDIR = TB_DOWN;
    EPwm1Regs.TBCTL.bit.CLKDIV = TB_DIV1;
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm1Regs.TBCTL.bit.SWFSYNC = 0x0;
    EPwm1Regs.TBCTL.bit.SYNCOSEL = TB_CTR_ZERO;
    EPwm1Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm1Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm1Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    /* Initialization */
    EPwm1Regs.TBPHS.bit.TBPHS = 0;
    EPwm1Regs.TBCTR = 0;
    EPwm1Regs.TBPRD = 500;
    /* Counter Compare (CC) */
    EPwm1Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm1Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm1Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    /* Action-Qualifier (AQ) */
    EPwm1Regs.AQCTLA.bit.CAU = AQ_CLEAR;
    EPwm1Regs.AQCTLA.bit.CAD = AQ_SET;
    /* Dead-Band (DB) */
    EPwm1Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
    EPwm1Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
    EPwm1Regs.DBCTL.bit.HALFCYCLE = 0x0;
    EPwm1Regs.DBCTL.bit.DEDB_MODE = 0x0;
    EPwm1Regs.DBCTL.bit.OUTSWAP = 0x0;
    EPwm1Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
    EPwm1Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
    EPwm1Regs.DBCTL.bit.LOADFEDMODE = 0x0;
    EPwm1Regs.DBCTL.bit.LOADREDMODE = 0x0;
    EPwm1Regs.DBCTL.bit.IN_MODE = DBA_ALL;
    EPwm1Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    EPwm1Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    EPwm1Regs.DBRED.bit.DBRED = 15;
    EPwm1Regs.DBFED.bit.DBFED = 15;

    // PWM2A & PWM2B
    /* Time-Base Control (TBCTL) */
    EPwm2Regs.TBCTL.bit.FREE_SOFT = 0x0;
    EPwm2Regs.TBCTL.bit.PHSDIR = TB_DOWN;
    EPwm2Regs.TBCTL.bit.CLKDIV = TB_DIV1;
    EPwm2Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm2Regs.TBCTL.bit.SWFSYNC = 0x0;
    EPwm2Regs.TBCTL.bit.SYNCOSEL = 0x0;
    EPwm2Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm2Regs.TBCTL.bit.PHSEN = TB_ENABLE;
    EPwm2Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    /* Initialization */
    EPwm2Regs.TBPHS.bit.TBPHS = 500;
    EPwm2Regs.TBCTR = 0;
    EPwm2Regs.TBPRD = 500;
    /* Counter Compare (CC) */
    EPwm2Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm2Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm2Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm2Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    /* Action-Qualifier (AQ) */
    EPwm2Regs.AQCTLA.bit.CAU = AQ_CLEAR;
    EPwm2Regs.AQCTLA.bit.CAD = AQ_SET;
    /* Dead-Band (DB) */
    EPwm2Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
    EPwm2Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
    EPwm2Regs.DBCTL.bit.HALFCYCLE = 0x0;
    EPwm2Regs.DBCTL.bit.DEDB_MODE = 0x0;
    EPwm2Regs.DBCTL.bit.OUTSWAP = 0x0;
    EPwm2Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
    EPwm2Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
    EPwm2Regs.DBCTL.bit.LOADFEDMODE = 0x0;
    EPwm2Regs.DBCTL.bit.LOADREDMODE = 0x0;
    EPwm2Regs.DBCTL.bit.IN_MODE = DBA_ALL;
    EPwm2Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    EPwm2Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    EPwm2Regs.DBRED.bit.DBRED = 15;
    EPwm2Regs.DBFED.bit.DBFED = 15;

    // PWM3A & PWM3B
    /* Time-Base Control (TBCTL) */
    EPwm3Regs.TBCTL.bit.FREE_SOFT = 0x0;
    EPwm3Regs.TBCTL.bit.PHSDIR = TB_DOWN;
    EPwm3Regs.TBCTL.bit.CLKDIV = TB_DIV1;
    EPwm3Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm3Regs.TBCTL.bit.SWFSYNC = 0x0;
    EPwm3Regs.TBCTL.bit.SYNCOSEL = 0x0;
    EPwm3Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm3Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm3Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    /* Initialization */
    EPwm3Regs.TBPHS.bit.TBPHS = 0;
    EPwm3Regs.TBCTR = 0;
    EPwm3Regs.TBPRD = 1000;
    /* Counter Compare (CC) */
    EPwm3Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm3Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm3Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm3Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    /* Action-Qualifier (AQ) */
    EPwm3Regs.AQCTLA.bit.CAU = AQ_CLEAR;
    EPwm3Regs.AQCTLA.bit.CAD = AQ_SET;
    /* Dead-Band (DB) */
    EPwm3Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
    EPwm3Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
    EPwm3Regs.DBCTL.bit.HALFCYCLE = 0x0;
    EPwm3Regs.DBCTL.bit.DEDB_MODE = 0x0;
    EPwm3Regs.DBCTL.bit.OUTSWAP = 0x0;
    EPwm3Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
    EPwm3Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
    EPwm3Regs.DBCTL.bit.LOADFEDMODE = 0x0;
    EPwm3Regs.DBCTL.bit.LOADREDMODE = 0x0;
    EPwm3Regs.DBCTL.bit.IN_MODE = DBA_ALL;
    EPwm3Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    EPwm3Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    EPwm3Regs.DBRED.bit.DBRED = 15;
    EPwm3Regs.DBFED.bit.DBFED = 15;
    /* Event Trigger (ET) */
    EPwm3Regs.ETSEL.bit.INTEN = 1;
    EPwm3Regs.ETSEL.bit.SOCAEN = 1;
    EPwm3Regs.ETSEL.bit.SOCBEN = 1;
    EPwm3Regs.ETSEL.bit.INTSEL = ET_CTR_PRD;
    EPwm3Regs.ETSEL.bit.SOCASEL = ET_CTR_PRD;
    EPwm3Regs.ETSEL.bit.SOCBSEL = ET_CTR_PRD;
    EPwm3Regs.ETPS.bit.INTPSSEL = 1;
    EPwm3Regs.ETPS.bit.SOCPSSEL = 1;
    EPwm3Regs.ETINTPS.bit.INTPRD2 = 1;
    EPwm3Regs.ETSOCPS.bit.SOCAPRD2 = 1;
    EPwm3Regs.ETSOCPS.bit.SOCBPRD2 = 1;
    EPwm3Regs.ETCLR.bit.INT = 1;
    EPwm3Regs.ETCLR.bit.SOCA = 1;
    EPwm3Regs.ETCLR.bit.SOCB = 1;

    // PWM4A & PWM4B
    /* Time-Base Control (TBCTL) */
    EPwm4Regs.TBCTL.bit.FREE_SOFT = 0x0;
    EPwm4Regs.TBCTL.bit.PHSDIR = TB_DOWN;
    EPwm4Regs.TBCTL.bit.CLKDIV = TB_DIV1;
    EPwm4Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm4Regs.TBCTL.bit.SWFSYNC = 0x0;
    EPwm4Regs.TBCTL.bit.SYNCOSEL = 0x0;
    EPwm4Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm4Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm4Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    /* Initialization */
    EPwm4Regs.TBPHS.bit.TBPHS = 0;
    EPwm4Regs.TBCTR = 0;
    EPwm4Regs.TBPRD = 1000;
    /* Counter Compare (CC) */
    EPwm4Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm4Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm4Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm4Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    /* Action-Qualifier (AQ) */
    EPwm4Regs.AQCTLA.bit.CAU = AQ_CLEAR;
    EPwm4Regs.AQCTLA.bit.CAD = AQ_SET;
    /* Dead-Band (DB) */
    EPwm4Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
    EPwm4Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
    EPwm4Regs.DBCTL.bit.HALFCYCLE = 0x0;
    EPwm4Regs.DBCTL.bit.DEDB_MODE = 0x0;
    EPwm4Regs.DBCTL.bit.OUTSWAP = 0x0;
    EPwm4Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
    EPwm4Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
    EPwm4Regs.DBCTL.bit.LOADFEDMODE = 0x0;
    EPwm4Regs.DBCTL.bit.LOADREDMODE = 0x0;
    EPwm4Regs.DBCTL.bit.IN_MODE = DBA_ALL;
    EPwm4Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    EPwm4Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    EPwm4Regs.DBRED.bit.DBRED = 15;
    EPwm4Regs.DBFED.bit.DBFED = 15;

    // PWM5A & PWM5B
    /* Time-Base Control (TBCTL) */
    EPwm5Regs.TBCTL.bit.FREE_SOFT = 0x0;
    EPwm5Regs.TBCTL.bit.PHSDIR = TB_DOWN;
    EPwm5Regs.TBCTL.bit.CLKDIV = TB_DIV1;
    EPwm5Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
    EPwm5Regs.TBCTL.bit.SWFSYNC = 0x0;
    EPwm5Regs.TBCTL.bit.SYNCOSEL = 0x0;
    EPwm5Regs.TBCTL.bit.PRDLD = TB_SHADOW;
    EPwm5Regs.TBCTL.bit.PHSEN = TB_DISABLE;
    EPwm5Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
    /* Initialization */
    EPwm5Regs.TBPHS.bit.TBPHS = 0;
    EPwm5Regs.TBCTR = 0;
    EPwm5Regs.TBPRD = 1000;
    /* Counter Compare (CC) */
    EPwm5Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
    EPwm5Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
    EPwm5Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
    EPwm5Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
    /* Action-Qualifier (AQ) */
    EPwm5Regs.AQCTLA.bit.CAU = AQ_CLEAR;
    EPwm5Regs.AQCTLA.bit.CAD = AQ_SET;
    /* Dead-Band (DB) */
    EPwm5Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
    EPwm5Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
    EPwm5Regs.DBCTL.bit.HALFCYCLE = 0x0;
    EPwm5Regs.DBCTL.bit.DEDB_MODE = 0x0;
    EPwm5Regs.DBCTL.bit.OUTSWAP = 0x0;
    EPwm5Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
    EPwm5Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
    EPwm5Regs.DBCTL.bit.LOADFEDMODE = 0x0;
    EPwm5Regs.DBCTL.bit.LOADREDMODE = 0x0;
    EPwm5Regs.DBCTL.bit.IN_MODE = DBA_ALL;
    EPwm5Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
    EPwm5Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
    EPwm5Regs.DBRED.bit.DBRED = 15;
    EPwm5Regs.DBFED.bit.DBFED = 15;

    // PWM6A & PWM6B
//    /* Time-Base Control (TBCTL) */
//    EPwm6Regs.TBCTL.bit.FREE_SOFT = 0x0;
//    EPwm6Regs.TBCTL.bit.PHSDIR = TB_DOWN;
//    EPwm6Regs.TBCTL.bit.CLKDIV = TB_DIV1;
//    EPwm6Regs.TBCTL.bit.HSPCLKDIV = TB_DIV1;
//    EPwm6Regs.TBCTL.bit.SWFSYNC = 0x0;
//    EPwm6Regs.TBCTL.bit.SYNCOSEL = 0x0;
//    EPwm6Regs.TBCTL.bit.PRDLD = TB_SHADOW;
//    EPwm6Regs.TBCTL.bit.PHSEN = TB_DISABLE;
//    EPwm6Regs.TBCTL.bit.CTRMODE = TB_COUNT_UPDOWN;
//    /* Initialization */
//    EPwm6Regs.TBPHS.bit.TBPHS = 0;
//    EPwm6Regs.TBCTR = 0;
//    EPwm6Regs.TBPRD = 1000;
//    /* Counter Compare (CC) */
//    EPwm6Regs.CMPCTL.bit.SHDWAMODE = CC_SHADOW;
//    EPwm6Regs.CMPCTL.bit.LOADAMODE = CC_CTR_ZERO;
//    EPwm6Regs.CMPCTL.bit.SHDWBMODE = CC_SHADOW;
//    EPwm6Regs.CMPCTL.bit.LOADBMODE = CC_CTR_ZERO;
//    /* Action-Qualifier (AQ) */
//    EPwm6Regs.AQCTLA.bit.CAU = AQ_CLEAR;
//    EPwm6Regs.AQCTLA.bit.CAD = AQ_SET;
//    /* Dead-Band (DB) */
//    EPwm6Regs.DBCTL2.bit.SHDWDBCTLMODE = 0x1;
//    EPwm6Regs.DBCTL2.bit.LOADDBCTLMODE = 0x0;
//    EPwm6Regs.DBCTL.bit.HALFCYCLE = 0x0;
//    EPwm6Regs.DBCTL.bit.DEDB_MODE = 0x0;
//    EPwm6Regs.DBCTL.bit.OUTSWAP = 0x0;
//    EPwm6Regs.DBCTL.bit.SHDWDBFEDMODE = 0x0;
//    EPwm6Regs.DBCTL.bit.SHDWDBREDMODE = 0x0;
//    EPwm6Regs.DBCTL.bit.LOADFEDMODE = 0x0;
//    EPwm6Regs.DBCTL.bit.LOADREDMODE = 0x0;
//    EPwm6Regs.DBCTL.bit.IN_MODE = DBA_ALL;
//    EPwm6Regs.DBCTL.bit.POLSEL = DB_ACTV_HIC;
//    EPwm6Regs.DBCTL.bit.OUT_MODE = DB_FULL_ENABLE;
//    EPwm6Regs.DBRED.bit.DBRED = 15;
//    EPwm6Regs.DBFED.bit.DBFED = 15;
//    /* Event Trigger (ET) */
//    EPwm6Regs.ETSEL.bit.INTEN = 1;
//    EPwm6Regs.ETSEL.bit.SOCAEN = 1;
//    EPwm6Regs.ETSEL.bit.SOCBEN = 1;
//    EPwm6Regs.ETSEL.bit.INTSEL = ET_CTR_PRD;
//    EPwm6Regs.ETSEL.bit.SOCASEL = ET_CTR_PRD;
//    EPwm6Regs.ETSEL.bit.SOCBSEL = ET_CTR_PRD;
//    EPwm6Regs.ETPS.bit.INTPSSEL = 1;
//    EPwm6Regs.ETPS.bit.SOCPSSEL = 1;
//    EPwm6Regs.ETINTPS.bit.INTPRD2 = 1;
//    EPwm6Regs.ETSOCPS.bit.SOCAPRD2 = 1;
//    EPwm6Regs.ETSOCPS.bit.SOCBPRD2 = 1;
//    EPwm6Regs.ETCLR.bit.INT = 1;
//    EPwm6Regs.ETCLR.bit.SOCA = 1;
//    EPwm6Regs.ETCLR.bit.SOCB = 1;

    CpuSysRegs.PCLKCR0.bit.TBCLKSYNC = 1;       // Enable the time-base clock (Synchronization)

    EDIS;
}
