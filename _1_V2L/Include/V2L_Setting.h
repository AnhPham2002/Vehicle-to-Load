#ifndef _V2L_SETTING_H_
#define _V2L_SETTING_H_

// This line sets the BUILDLEVEL to one of the available choices.
#define BUILDLEVEL LEVEL3

// Following is the list of the Build Level choices.
#define LEVEL1 1            // Open loop (without voltage balancing control on the two capacitors).
#define LEVEL2 2            // Open loop (with voltage balancing control on the two capacitors).
#define LEVEL3 3            // Open loop DC-DC and close loop DC-AC.
#define LEVEL4 4            // Close loop DC-DC and open loop DC-AC.
#define LEVEL5 5            // Close loop V2L (400V).

// Input Voltage Test
#define VOLTAGE_LEVEL 80

//
// Reference
//
/* Reference Value */
#if (VOLTAGE_LEVEL == 80)
#define VDC_REF     80.0
#define VAC_REF     24.0    //Open Loop: 126
#elif (VOLTAGE_LEVEL == 200)
#define VDC_REF     200.0
#define VAC_REF     60.0    //Open Loop: 126
#elif (VOLTAGE_LEVEL == 300)
#define VDC_REF     300.0
#define VAC_REF     90.0    //Open Loop: 126
#elif (VOLTAGE_LEVEL == 400)
#define VDC_REF     400.0
#define VAC_REF     120.0    //Open Loop: 126
#endif

/* Ramp Parameter */
#define RAMP_COEFFICIENT_DC 0
#define RAMP_MAX_DC         60e-5
#define RAMP_MIN_DC         20e-5
#define RAMP_COEFFICIENT_AC 0
#define RAMP_MAX_AC         60e-5
#define RAMP_MIN_AC         20e-5

//
// Controller Parameter
//
/* Boost Inductor 1 Current Loop */
#define PI_KP_ILB1  0.01
#define PI_KI_ILB1  0
#define PI_KC_ILB1  0
#define PI_ILB1_MAX 1
#define PI_ILB1_MIN -1
/* Boost Inductor 2 Current Loop */
#define PI_KP_ILB2  0.01
#define PI_KI_ILB2  0
#define PI_KC_ILB2  0
#define PI_ILB2_MAX 1
#define PI_ILB2_MIN -1
/* DC Output Current Loop */
#define PI_KP_IDC   0
#define PI_KI_IDC   0
#define PI_KC_IDC   0
#define PI_IDC_MAX  1
#define PI_IDC_MIN  -1
/* DC Output Voltage Loop */
#define PI_KP_VDC   0.01
#define PI_KI_VDC   0.001
#define PI_KC_VDC   0
#define PI_VDC_MAX  0.9
#define PI_VDC_MIN  -0.9
/* Balancing Inductor Current Loop */
#define PI_KP_ILX   0.001//1e-4//0.001
#define PI_KI_ILX   0//1e-8//0
#define PI_KC_ILX   0.7
#define PI_ILX_MAX  0.9
#define PI_ILX_MIN  -0.9
/* Balancing Capacitor Voltage Loop */
#define PI_KP_VCX   2//2//20
#define PI_KI_VCX   0.1//1e-6//0.1
#define PI_KC_VCX   0.2
#define PI_VCX_MAX  10
#define PI_VCX_MIN  -10
/* Phase A Inductor Current Loop */
#define PR_KP_ILA   1e-6
#define PR_KR_ILA   0.0001//0.0007
#define PR_KC_ILA   0.5
#define PR_ILA_MAX  0.98
#define PR_ILA_MIN  -0.98
/* Phase A Output Voltage Loop */
#define PR_KP_VAN   0.2
#define PR_KR_VAN   0.001//0.002
#define PR_KC_VAN   0
#define PR_VAN_MAX  10
#define PR_VAN_MIN  -10
/* Phase B Inductor Current Loop */
#define PR_KP_ILB   1e-6
#define PR_KR_ILB   0.0001
#define PR_KC_ILB   0.5
#define PR_ILB_MAX  0.98
#define PR_ILB_MIN  -0.98
/* Phase B Output Voltage Loop */
#define PR_KP_VBN   0.2
#define PR_KR_VBN   0.001
#define PR_KC_VBN   0
#define PR_VBN_MAX  10
#define PR_VBN_MIN  -10
/* PR Controller Parameter */
#define PR_TSV                  2e-4
#define PR_TSI                  2e-5
#define NUMBER_SAMPLING_LEAD    2
#define HARMONIC_ORDER          1
#define FUND_FREQ               50

#define FREQ_INIT   100e3   // Initial Frequency Close Loop LLC Full Bridge

//
// Low pass filter
//
#define LPF_FC_ILB1 1e3
#define LPF_FC_ILB2 1e3
#define LPF_FC_IDC 1e3
#define LPF_FC_VDC 10e3
#define LPF_FC_ILX 1e3
#define LPF_FC_VC1 10e3
#define LPF_FC_VC2 10e3
#define LPF_FC_ILA 1e3
#define LPF_FC_VAN 25e3
#define LPF_FC_ILB 1e3
#define LPF_FC_VBN 25e3
#define LPF_TS 2e-5

//
// DOB
//
#define FILT_CAP 6e-6
#define DOB_TS 1e-4
#define DOB_FC 2000

//
// ADC
//
/* ADC configuration */
#define ILB1_ADC    AdcaResultRegs.ADCRESULT5
#define ILB2_ADC    AdcaResultRegs.ADCRESULT6
#define IDC_ADC     AdcbResultRegs.ADCRESULT2
#define VDC_ADC     AdcaResultRegs.ADCRESULT4
#define ILX_ADC     AdccResultRegs.ADCRESULT0
#define VC1_ADC     AdccResultRegs.ADCRESULT1
#define VC2_ADC     AdcbResultRegs.ADCRESULT1
#define ILA_ADC     AdcaResultRegs.ADCRESULT0
#define VAN_ADC     AdcaResultRegs.ADCRESULT1
#define ILB_ADC     AdcbResultRegs.ADCRESULT0
#define VBN_ADC     AdcaResultRegs.ADCRESULT2
//#define VBN_ADC     AdcbResultRegs.ADCRESULT3

#if (VOLTAGE_LEVEL == 80)
/* GAIN from ADC to Real Value */
#define ILB1_GAIN 0.0014       //0.0014
#define ILB2_GAIN 0.0014       //0.0014
#define IDC_GAIN 0.017         //0.017
#define VDC_GAIN 0.1262        //0.1262
#define ILX_GAIN 0.0174        //0.0174
#define VC1_GAIN 0.0726        //0.0726
#define VC2_GAIN 0.0712        //0.0712
#define ILA_GAIN 0.013         //0.013
#define VAN_GAIN 0.224         //0.224
#define ILB_GAIN 0.013         //0.013
#define VBN_GAIN 0.2295        //0.2295
/* Offset Signal */
#define ILB1_OFFSET 0
#define ILB2_OFFSET 0
#define IDC_OFFSET 2030         //2130
#define VDC_OFFSET 3            //0
#define ILX_OFFSET 2032         //2032
#define VC1_OFFSET 7            //7
#define VC2_OFFSET 7            //7
#define ILA_OFFSET 2043         //2048
#define VAN_OFFSET 2049         //2049
#define ILB_OFFSET 2048         //2040
#define VBN_OFFSET 2056         //2056
#elif (VOLTAGE_LEVEL == 200)
//* GAIN from ADC to Real Value */
#define ILB1_GAIN 0.0014       //0.0014
#define ILB2_GAIN 0.0014       //0.0014
#define IDC_GAIN 0.017         //0.017
#define VDC_GAIN 0.128         //0.128
#define ILX_GAIN 0.0174        //0.0174
#define VC1_GAIN 0.0733        //0.0733
#define VC2_GAIN 0.073         //0.073
#define ILA_GAIN 0.0155        //0.0155
#define VAN_GAIN 0.2315        //0.2315
#define ILB_GAIN 0.016         //0.016
#define VBN_GAIN 0.235         //0.235
/* Offset Signal */
#define ILB1_OFFSET 0
#define ILB2_OFFSET 0
#define IDC_OFFSET 2030         //2130
#define VDC_OFFSET 3            //0
#define ILX_OFFSET 2032         //2032
#define VC1_OFFSET 7            //7
#define VC2_OFFSET 7            //7
#define ILA_OFFSET 2025         //2025
#define VAN_OFFSET 2043         //2057
#define ILB_OFFSET 2033         //2033
#define VBN_OFFSET 2048         //2060
#elif (VOLTAGE_LEVEL == 300)
//* GAIN from ADC to Real Value */
#define ILB1_GAIN 0.0014       //0.0014
#define ILB2_GAIN 0.0014       //0.0014
#define IDC_GAIN 0.017         //0.017
#define VDC_GAIN 0.128         //0.128
#define ILX_GAIN 0.0174        //0.0174
#define VC1_GAIN 0.071         //0.071
#define VC2_GAIN 0.0708        //0.0708
#define ILA_GAIN 0.0155        //0.0155
#define VAN_GAIN 0.2343        //0.2343
#define ILB_GAIN 0.016         //0.016
#define VBN_GAIN 0.238         //0.238
/* Offset Signal */
#define ILB1_OFFSET 0
#define ILB2_OFFSET 0
#define IDC_OFFSET 2030         //2130
#define VDC_OFFSET 3            //0
#define ILX_OFFSET 2032         //2032
#define VC1_OFFSET 7            //7
#define VC2_OFFSET 7            //7
#define ILA_OFFSET 2025         //2025
#define VAN_OFFSET 2079         //2079
#define ILB_OFFSET 2033         //2033
#define VBN_OFFSET 2074         //2074
#elif (VOLTAGE_LEVEL == 400)
//* GAIN from ADC to Real Value */
#define ILB1_GAIN 0.0014       //0.0014
#define ILB2_GAIN 0.0014       //0.0014
#define IDC_GAIN 0.017         //0.017
#define VDC_GAIN 0.125         //0.125
#define ILX_GAIN 0.0174        //0.0174
#define VC1_GAIN 0.0702        //0.0702
#define VC2_GAIN 0.0702        //0.0702
#define ILA_GAIN 0.0155        //0.0155
#define VAN_GAIN 0.2375        //0.2375
#define ILB_GAIN 0.016         //0.016
#define VBN_GAIN 0.2407        //0.2407
/* Offset Signal */
#define ILB1_OFFSET 0
#define ILB2_OFFSET 0
#define IDC_OFFSET 2030         //2130
#define VDC_OFFSET 3            //0
#define ILX_OFFSET 2032         //2032
#define VC1_OFFSET 7            //7
#define VC2_OFFSET 7            //7
#define ILA_OFFSET 2025         //2025
#define VAN_OFFSET 2110         //2110
#define ILB_OFFSET 2033         //2033
#define VBN_OFFSET 2095         //2108
#endif

#endif /* _V2L_SETTING_H_ */
