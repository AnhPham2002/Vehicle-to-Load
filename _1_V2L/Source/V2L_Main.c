#include "V2L_Main.h"

// Object for data transfer from CPU to CLA
#pragma DATA_SECTION(CpuToCLA,"CpuToCla1MsgRAM");
volatile CPU_TO_CLA CpuToCLA;

// Object for data transfer from CLA to CPU
#pragma DATA_SECTION(ClaToCPU,"Cla1ToCpuMsgRAM");
volatile  CLA_TO_CPU ClaToCPU;

void main()
{
    // Device
    DeviceInit();

    // CLA
    CLA_Init();
    Cla1ForceTask8();

    // ADC
    ADCA_Init();
    ADCB_Init();
    ADCC_Init();

    // PWM
    PWM_Conf();

    // PIE
    EALLOW;
    PieVectTable.EPWM3_INT = &epwm_isr;

    PieCtrlRegs.PIEIER11.bit.INTx1 = 1;
    IER |= M_INT11;
    PieCtrlRegs.PIEIER3.bit.INTx3 = 1;
    IER |= M_INT3;
    EINT;
    EDIS;

    // GPIO
    GPIO_Init();

    // Enable global Interrupts and higher priority real-time debug events.
    EINT;  // Enable Global interrupt INTM
    ERTM;  // Enable Global real-time interrupt DBGM

    GpioDataRegs.GPASET.bit.GPIO31 = 1;
    GpioDataRegs.GPBSET.bit.GPIO34 = 1;

    // CPU to CLA
    #if (BUILDLEVEL == LEVEL1 || LEVEL2 || LEVEL3)
    CpuToCLA.Fsw_DC = 100e3;
    CpuToCLA.Duty_DC = 0.395;
    #endif

    #if (BUILDLEVEL == LEVEL1)
    CpuToCLA.Duty_BC = 0.5;
    #endif

    CpuToCLA.VDC_Ref = VDC_REF;
    CpuToCLA.VAC_Ref = VAC_REF;

    DRS.RSTS.RST1 = 1;
    DRS.RSTS.RST2 = 1;
    DRS.RSTS.RST3 = 1;
    DRS.RSTS.RST4 = 1;
    DRS.RSTS.RST5 = 1;

    while (1)
    {
        DRS.FLTS.FLTHS1 = GPIO_readPin(FLT1H);
        DRS.FLTS.FLTLS1 = GPIO_readPin(FLT1L);
        DRS.FLTS.FLTHS2 = GPIO_readPin(FLT2H);
        DRS.FLTS.FLTLS2 = GPIO_readPin(FLT2L);
        DRS.FLTS.FLTHS3 = GPIO_readPin(FLT3H);
        DRS.FLTS.FLTLS3 = GPIO_readPin(FLT3L);
        DRS.FLTS.FLTHS4 = GPIO_readPin(FLT4H);
        DRS.FLTS.FLTLS4 = GPIO_readPin(FLT4L);
        DRS.FLTS.FLTHS5 = GPIO_readPin(FLT5H);
        DRS.FLTS.FLTLS5 = GPIO_readPin(FLT5L);
//        if (STARTS.START_DCDC == 0)
//        {
//            GpioDataRegs.GPASET.bit.GPIO31 = 1;
//            GpioDataRegs.GPBSET.bit.GPIO34 = 1;
//        }
//        else
//        {
            if(DRS.FLTS.FLTHS1 == 0 || DRS.FLTS.FLTLS1 == 0 ||
               DRS.FLTS.FLTHS2 == 0 || DRS.FLTS.FLTLS2 == 0 ||
               DRS.FLTS.FLTHS3 == 0 || DRS.FLTS.FLTLS3 == 0 ||
               DRS.FLTS.FLTHS4 == 0 || DRS.FLTS.FLTLS4 == 0 ||
               DRS.FLTS.FLTHS5 == 0 || DRS.FLTS.FLTLS5 == 0)
            {
                GpioDataRegs.GPBTOGGLE.bit.GPIO34 = 1;
                GpioDataRegs.GPASET.bit.GPIO31 = 1;
                DELAY_US(100000);
            }
            else
            {
                GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1;
                GpioDataRegs.GPBSET.bit.GPIO34 = 1;
                DELAY_US(1000000);
            }
//        }
    }
}

// PWM ISR
__interrupt void epwm_isr(void)
{
    CpuToCLA.STARTS.START_DCDC = STARTS.START_DCDC;
    CpuToCLA.STARTS.START_DCAC = STARTS.START_DCAC;

    GPIO_writePin(DR1_RST, DRS.RSTS.RST1 * STARTS.START_DCDC);
    GPIO_writePin(DR2_RST, DRS.RSTS.RST2 * STARTS.START_DCDC);
    GPIO_writePin(DR3_RST, DRS.RSTS.RST3 * STARTS.START_DCAC);
    GPIO_writePin(DR4_RST, DRS.RSTS.RST4 * STARTS.START_DCAC);
    GPIO_writePin(DR5_RST, DRS.RSTS.RST5 * STARTS.START_DCAC);

    switch (Signal_Channel)
    {
        case 1:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iLb1;
            break;
        }
        case 2:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iLb2;
            break;
        }
        case 3:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iDC;
            break;
        }
        case 4:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.vDC;
            break;
        }
        case 5:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iLx;
            break;
        }
        case 6:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.vC1;
            break;
        }
        case 7:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.vC2;
            break;
        }
        case 8:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iLA;
            break;
        }
        case 9:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.vAN;
            break;
        }
        case 10:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.iLB;
            break;
        }
        case 11:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.ADC_CPU.vBN;
            break;
        }

        case 12:
        {
            Signal_Read[Signal_Read_index] = (float)(ILB1_ADC);
            break;
        }
        case 13:
        {
            Signal_Read[Signal_Read_index] = (float)(ILB2_ADC);
            break;
        }
        case 14:
        {
            Signal_Read[Signal_Read_index] = (float)(IDC_ADC);
            break;
        }
        case 15:
        {
            Signal_Read[Signal_Read_index] = (float)(VDC_ADC);
            break;
        }
        case 16:
        {
            Signal_Read[Signal_Read_index] = (float)(ILX_ADC);
            break;
        }
        case 17:
        {
            Signal_Read[Signal_Read_index] = (float)(VC1_ADC);
            break;
        }
        case 18:
        {
            Signal_Read[Signal_Read_index] = (float)(VC2_ADC);
            break;
        }
        case 19:
        {
            Signal_Read[Signal_Read_index] = (float)(ILA_ADC);
            break;
        }
        case 20:
        {
            Signal_Read[Signal_Read_index] = (float)(VAN_ADC);
            break;
        }
        case 21:
        {
            Signal_Read[Signal_Read_index] = (float)(ILB_ADC);
            break;
        }
        case 22:
        {
            Signal_Read[Signal_Read_index] = (float)(VBN_ADC);
            break;
        }

        case 23:
        {
            Signal_Read[Signal_Read_index] = CpuToCLA.ThetaValue;
            break;
        }

        case 24:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.CUR_REF_CPU.iLb12;
            break;
        }
        case 25:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.CUR_REF_CPU.iDC;
            break;
        }
        case 26:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.CUR_REF_CPU.iLx;
            break;
        }
        case 27:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.CUR_REF_CPU.iLA;
            break;
        }
        case 28:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.CUR_REF_CPU.iLB;
            break;
        }

        case 29:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.DOB_CPU.phaseA;
            break;
        }
        case 30:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.DOB_CPU.phaseB;
            break;
        }

        case 31:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.MEASUARE_CPU.duty1;
            break;
        }
        case 32:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.MEASUARE_CPU.duty2;
            break;
        }
        case 33:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.MEASUARE_CPU.duty3;
            break;
        }
        case 34:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.MEASUARE_CPU.duty4;
            break;
        }
        case 35:
        {
            Signal_Read[Signal_Read_index] = ClaToCPU.MEASUARE_CPU.duty5;
            break;
        }
    }
    Signal_Read_index = (Signal_Read_index == Signal_Sample_Number - 1) ? 0 : (Signal_Read_index + 1);

    CpuToCLA.ThetaValue = Theta_index * Theta_step;
    Theta_index = (Theta_index == Theta_Sample_Number - 1) ? 0 : (Theta_index + 1);

    // Clear INT flag
    EPwm3Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP3;
}

// CLA ISR
__interrupt void cla1Isr1 ()
{
    AdcaRegs.ADCINTFLGCLR.bit.ADCINT1 = 1; //make sure INT1 flag is cleared
    PieCtrlRegs.PIEACK.all = (PIEACK_GROUP1 | PIEACK_GROUP11);

    // Acknowledge the end-of-task interrupt for task 1
    PieCtrlRegs.PIEACK.all = M_INT11;//0400=0000 0100 0000 0000
}

__interrupt void cla1Isr2 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr3 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr4 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr5 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr6 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr7 ()
{
    asm(" ESTOP0");
}

__interrupt void cla1Isr8 ()
{
    // Acknowledge the end-of-task interrupt for task 8
    PieCtrlRegs.PIEACK.all = M_INT11;
}

// Setup OCP limits and digital filter parameters of CMPSS
//void  CMPSS_DIG_FILTER(volatile struct CMPSS_REGS *v, Uint16 curHi, Uint16 curLo)
//{
//    // comparator references
//    v->DACHVALS.bit.DACVAL = curHi;   // positive max current limit
//    v->DACLVALS.bit.DACVAL = curLo;   // negative max current limit
//
//    // digital filter settings - HIGH side
//    v->CTRIPHFILCLKCTL.bit.CLKPRESCALE = clkPrescale;    // set time between samples, max : 1023
//    v->CTRIPHFILCTL.bit.SAMPWIN        = sampwin;        // # of samples in window, max : 31
//    v->CTRIPHFILCTL.bit.THRESH         = thresh;         // recommended : thresh > sampwin/2
//
//    // digital filter settings - LOW side
//    v->CTRIPLFILCLKCTL.bit.CLKPRESCALE = clkPrescale;    // Max count of 1023 */
//    v->CTRIPLFILCTL.bit.SAMPWIN        = sampwin;        // # of samples in window, max : 31
//    v->CTRIPLFILCTL.bit.THRESH         = thresh;         // recommended : thresh > sampwin/2
//
//    return;
//}
//void TripZone_Protection(void)
//{
//    // Configure Trip Mechanism for the Motor control software
//    // -Cycle by cycle trip on CPU halt
//    // -One shot IPM trip zone trip
//    // These trips need to be repeated for EPWM1 ,2 & 3
//
//    //===========================================================================
//    //Motor Control Trip Config, EPwm1,2,3
//    //===========================================================================
//    EALLOW;
//    // CPU Halt Trip
//
//    EPwm1Regs.TZSEL.bit.OSHT1   = 1;  //enable TZ1 for OSHT
//    EPwm2Regs.TZSEL.bit.OSHT1   = 1;  //enable TZ1 for OSHT
//    EPwm3Regs.TZSEL.bit.OSHT1   = 1;  //enable TZ1 for OSHT
//    EPwm4Regs.TZSEL.bit.OSHT1   = 1;  //enable TZ1 for OSHT
//    EPwm5Regs.TZSEL.bit.OSHT1   = 1;  //enable TZ1 for OSHT
//
//
//    // What do we want the OST/CBC events to do?
//    // TZA events can force EPWMxA
//    // TZB events can force EPWMxB
//
//    //
//    EPwm1Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm2Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm2Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm3Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm3Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm3Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm3Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm4Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm4Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm5Regs.TZCTL.bit.TZA = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm5Regs.TZCTL.bit.TZB = TZ_FORCE_LO; // EPWMxB will go low
//
//    // Enable TZ interrupt
//    // EPwm1Regs.TZEINT.bit.OST = 1;
//
//    EDIS;
//
//    // Clear any spurious OV trip
//    EPwm1Regs.TZCLR.bit.OST = 1;
//    EPwm2Regs.TZCLR.bit.OST = 1;
//    EPwm3Regs.TZCLR.bit.OST = 1;
//    EPwm4Regs.TZCLR.bit.OST = 1;
//    EPwm5Regs.TZCLR.bit.OST = 1;
//}

//void cmpssConfig(volatile struct CMPSS_REGS *v, int16 Hi, int16 Lo)
//{
//    /*
//    //------------------------------------------------------
//     CMPIN1P -> ADCINA2
//     CMPIN1N -> ADCINA3
//     CMPIN2P -> ADCINA4
//     CMPIN2N -> ADCINA5
//     CMPIN4P -> ADCIN14
//     CMPIN4N -> ADCIN15
//
//     CMPIN3P -> ADCINB2
//     CMPIN3N -> ADCINB3
//
//     CMPIN6P -> ADCINC2
//     CMPIN6N -> ADCINC3
//     CMPIN5P -> ADCINC4
//     CMPIN5N -> ADCINC5
//
//     CMPIN7P -> ADCIND0
//     CMPIN7N -> ADCIND1
//     CMPIN8P -> ADCIND2
//     CMPIN8N -> ADCIND3
//
//    */
//    //------------------------------------------------------
//    // Set up COMPCTL register
//    EALLOW;
//    v->COMPCTL.bit.COMPDACE    = 1;             // Enable CMPSS
//    v->COMPCTL.bit.COMPLSOURCE = NEGIN_DAC;     // NEG signal from DAC for COMP-L
//    v->COMPCTL.bit.COMPHSOURCE = NEGIN_DAC;     // NEG signal from DAC for COMP-H
//    v->COMPCTL.bit.COMPHINV    = 0;             // COMP-H output is NOT inverted
//    v->COMPCTL.bit.COMPLINV    = 1;             // COMP-L output is inverted
//    v->COMPCTL.bit.ASYNCHEN    = 0;             // Disable aynch COMP-H ouput
//    v->COMPCTL.bit.ASYNCLEN    = 0;             // Disable aynch COMP-L ouput
//    v->COMPCTL.bit.CTRIPHSEL    = CTRIP_FILTER; // Dig filter output ==> CTRIPH
//    v->COMPCTL.bit.CTRIPOUTHSEL = CTRIP_FILTER; // Dig filter output ==> CTRIPOUTH
//    v->COMPCTL.bit.CTRIPLSEL    = CTRIP_FILTER; // Dig filter output ==> CTRIPL
//    v->COMPCTL.bit.CTRIPOUTLSEL = CTRIP_FILTER; // Dig filter output ==> CTRIPOUTL
//
//    // Set up COMPHYSCTL register
//    v->COMPHYSCTL.bit.COMPHYS   = 2; // COMP hysteresis set to 2x typical value
//
//    // set up COMPDACCTL register
//    v->COMPDACCTL.bit.SELREF    = REFERENCE_VDDA_CMPSS; // VDDA is REF for CMPSS DACs
//    v->COMPDACCTL.bit.SWLOADSEL = 0; // DAC updated on sysclock
//    v->COMPDACCTL.bit.DACSOURCE = 0; // Ramp bypassed
//
//    // Load DACs - High and Low
//    v->DACHVALS.bit.DACVAL = Hi;     // Set DAC-H to allowed MAX +ve current
//    v->DACLVALS.bit.DACVAL = Lo;     // Set DAC-L to allowed MAX -ve current
//
//    // digital filter settings - HIGH side
//    v->CTRIPHFILCLKCTL.bit.CLKPRESCALE = clkPrescale; // set time between samples, max : 1023
//    v->CTRIPHFILCTL.bit.SAMPWIN        = sampwin;     // # of samples in window, max : 31
//    v->CTRIPHFILCTL.bit.THRESH         = thresh;      // recommended : thresh > sampwin/2
//    v->CTRIPHFILCTL.bit.FILINIT        = 1;           // Init samples to filter input value
//
//    // digital filter settings - LOW side
//    v->CTRIPLFILCLKCTL.bit.CLKPRESCALE = clkPrescale; // set time between samples, max : 1023
//    v->CTRIPLFILCTL.bit.SAMPWIN        = sampwin;     // # of samples in window, max : 31
//    v->CTRIPLFILCTL.bit.THRESH         = thresh;      // recommended : thresh > sampwin/2
//    v->CTRIPLFILCTL.bit.FILINIT        = 1;           // Init samples to filter input value
//
//    // Clear the status register for latched comparator events
//    v->COMPSTSCLR.bit.HLATCHCLR = 1;
//    v->COMPSTSCLR.bit.LLATCHCLR = 1;
//    EDIS;
//    return;
//}
//
//void CMPSS_Protection(void)
//{
//
//    // LEM Current (ADC B2, COMP3), High Low Compare event trips
//    LEM_curHi = 2048 + LEM(curLimit);
//    LEM_curLo = 2048 - LEM(curLimit);
//    cmpssConfig(&Cmpss3Regs, LEM_curHi, LEM_curLo);  //Enable CMPSS3 - LEM CURRENT
//
//    EALLOW;
//    // Configure TRIP 4 to OR the High and Low trips from both comparator 1 & 3
//    // Clear everything first
//    EPwmXbarRegs.TRIP4MUX0TO15CFG.all  = 0x0000;
//    EPwmXbarRegs.TRIP4MUX16TO31CFG.all = 0x0000;
//    // Enable Muxes for ored input of CMPSS1H and 1L, i.e. .1 mux for Mux0
//    EPwmXbarRegs.TRIP4MUX0TO15CFG.bit.MUX4  = 1;  //cmpss3 - tripH or tripL
//
//    // Disable all the muxes first
//    EPwmXbarRegs.TRIP4MUXENABLE.all = 0x0000;
//    // Enable Mux 4 to generate TRIP4
//    EPwmXbarRegs.TRIP4MUXENABLE.bit.MUX4  = 1;
//
//
//    //
//    // Configure CTRIPOUTH output pin
//    //Configure OUTPUTXBAR3 to be CTRIPOUT1H
//    //
//    OutputXbarRegs.OUTPUT3MUX0TO15CFG.bit.MUX4 = 0;
//
//    //
//    //Enable OUTPUTXBAR3 Mux for Output
//    //
//    OutputXbarRegs.OUTPUT3MUXENABLE.bit.MUX4 = 1;
//
//
//    EPwm1Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm1Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm1Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm1Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm1Regs.TZSEL.bit.DCAEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm1Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm1Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm1Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm1Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm1Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm2Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm2Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm2Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm2Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm2Regs.TZSEL.bit.DCAEVT1         = 1;
//
//    EPwm2Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm2Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm2Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm2Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm2Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm3Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm3Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm3Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm3Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm3Regs.TZSEL.bit.DCAEVT1         = 1;
//
//    EPwm3Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm3Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm3Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm3Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm3Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm4Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm4Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm4Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm4Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm4Regs.TZSEL.bit.DCAEVT1         = 1;
//
//    EPwm4Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm4Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm4Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm4Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm4Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm5Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm5Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm5Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm5Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm5Regs.TZSEL.bit.DCAEVT1         = 1;
//
//    EPwm5Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm5Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm5Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm5Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm5Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    EPwm6Regs.DCTRIPSEL.bit.DCAHCOMPSEL = 3; //Trip 4 is the input to the DCAHCOMPSEL
//    EPwm6Regs.TZDCSEL.bit.DCAEVT1       = TZ_DCAH_HI;
//    EPwm6Regs.DCACTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm6Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm6Regs.TZSEL.bit.DCAEVT1         = 1;
//
//    EPwm6Regs.DCTRIPSEL.bit.DCBHCOMPSEL = 3; //Trip 4 is the input to the DCBHCOMPSEL
//    EPwm6Regs.TZDCSEL.bit.DCBEVT1       = TZ_DCBH_HI;
//    EPwm6Regs.DCBCTL.bit.EVT1SRCSEL     = DC_EVT1;
//    EPwm6Regs.DCBCTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;
//    EPwm6Regs.TZSEL.bit.DCBEVT1         = 1;           // 1/0 - Enable/Disable One Shot Mode
//
//    // What do we want the DCAEVT1 events to do?
//    // TZA events can force EPWMxA
//    // TZB events can force EPWMxB
//
//    EPwm1Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm1Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm2Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm2Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm3Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm3Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm3Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm3Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm4Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm4Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm5Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm5Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//    EPwm6Regs.TZCTL.bit.DCAEVT1 = TZ_FORCE_LO; // EPWMxA will go low
//    EPwm6Regs.TZCTL.bit.DCBEVT1 = TZ_FORCE_LO; // EPWMxB will go low
//
//
//    // Clear any spurious OV trip
//    EPwm1Regs.TZCLR.bit.DCAEVT1 = 1;
//    EPwm2Regs.TZCLR.bit.DCAEVT1 = 1;
//    EPwm3Regs.TZCLR.bit.DCAEVT1 = 1;
//    EPwm4Regs.TZCLR.bit.DCAEVT1 = 1;
//    EPwm5Regs.TZCLR.bit.DCAEVT1 = 1;
//    EPwm6Regs.TZCLR.bit.DCAEVT1 = 1;
//
//    // Clear any spurious OV trip
//    EPwm1Regs.TZCLR.bit.DCBEVT1 = 1;
//    EPwm2Regs.TZCLR.bit.DCBEVT1 = 1;
//    EPwm3Regs.TZCLR.bit.DCBEVT1 = 1;
//    EPwm4Regs.TZCLR.bit.DCBEVT1 = 1;
//    EPwm5Regs.TZCLR.bit.DCBEVT1 = 1;
//    EPwm6Regs.TZCLR.bit.DCBEVT1 = 1;
//
//    EDIS;
//}
