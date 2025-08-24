#include <DAC_Conf.h>

void DACA_Init()
{
    EALLOW;
    CpuSysRegs.PCLKCR16.bit.DAC_A = 1;
    DacaRegs.DACCTL.bit.SYNCSEL = 2;
    DacaRegs.DACCTL.bit.LOADMODE = 0;
    DacaRegs.DACCTL.bit.DACREFSEL = 1;
    DacaRegs.DACOUTEN.bit.DACOUTEN = 1;
    DacaRegs.DACVALS.bit.DACVALS = 2047;
    EDIS;
}

void DACB_Init()
{
    EALLOW;
    CpuSysRegs.PCLKCR16.bit.DAC_B = 1;
    DacbRegs.DACCTL.bit.SYNCSEL = 2;
    DacbRegs.DACCTL.bit.LOADMODE = 0;
    DacbRegs.DACCTL.bit.DACREFSEL = 1;
    DacbRegs.DACOUTEN.bit.DACOUTEN = 1;
    DacbRegs.DACVALS.bit.DACVALS = 2047;
    EDIS;
}

void DACC_Init()
{
    EALLOW;
    CpuSysRegs.PCLKCR16.bit.DAC_C = 1;
    DaccRegs.DACCTL.bit.SYNCSEL = 2;
    DaccRegs.DACCTL.bit.LOADMODE = 0;
    DaccRegs.DACCTL.bit.DACREFSEL = 1;
    DaccRegs.DACOUTEN.bit.DACOUTEN = 1;
    DaccRegs.DACVALS.bit.DACVALS = 2047;
    EDIS;
}
