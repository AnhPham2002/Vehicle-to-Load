/*
 * Calculator_RMS.h
 *
 *  Created on: 05 Aug 2023
 *      Author: NghiaLQ
 */

#ifndef _CALCULATOR_RMS_PV_H_
#define _CALCULATOR_RMS_PV_H_

typedef struct {
    float32 VabG;                   // Input: Sine Signal
    float32 VcbG;                   // Input: Sine Signal

	float32	VaG;   				    // Input: Sine Signal
    float32 VbG;                    // Input: Sine Signal
    float32 VcG;                    // Input: Sine Signal

    float32 IaInv;                  // Input: Sine Signal
    float32 IbInv;                  // Input: Sine Signal
    float32 IcInv;                  // Input: Sine Signal

    float32 VabG_rms;               // Output: RMS Value
    float32 VcbG_rms;               // Output: RMS Value

    float32 VaG_rms;   			    // Output: RMS Value
    float32 VbG_rms;                // Output: RMS Value
    float32 VcG_rms;                // Output: RMS Value


    float32 IaInv_rms;              // Output: RMS Value
    float32 IbInv_rms;              // Output: RMS Value
    float32 IcInv_rms;              // Output: RMS Value


    float32 VabG_sum_rms;           // Output: RMS Value
    float32 VcbG_sum_rms;           // Output: RMS Value

    float32 VaG_sum_rms;            // Output: RMS Value
    float32 VbG_sum_rms;            // Output: RMS Value
    float32 VcG_sum_rms;            // Output: RMS Value

    float32 IaInv_sum_rms;          // Output: RMS Value
    float32 IbInv_sum_rms;          // Output: RMS Value
    float32 IcInv_sum_rms;          // Output: RMS Value

	int32	nsamples;			    // Internal: No of samples in one cycle of the sine wave
	int32   nsamplesTB;			    // Internal: Number samples signals
	float32 inv_sqrt_nsamples;	    // Internal: sqrt(1/( No of samples in one cycle of the sine wave))
} CALCULATOR_RMS_PV_CLA;

#define CALCULATOR_RMS_PV_CLA_INIT(v)	    \
        v.VabG_rms = 0;                     \
        v.VcbG_rms = 0;                     \
        v.VaG_rms = 0;                      \
        v.VbG_rms = 0;                      \
        v.VcG_rms = 0;                      \
                                            \
        v.IaInv_rms = 0;                    \
        v.IbInv_rms = 0;                    \
        v.IcInv_rms = 0;                    \
		                                    \
        v.VaG_sum_rms = 0;                  \
        v.VbG_sum_rms = 0;                  \
        v.VcG_sum_rms = 0;                  \
                                            \
        v.IaInv_sum_rms = 0;                \
        v.IbInv_sum_rms = 0;                \
        v.IcInv_sum_rms = 0;                \
		v.nsamples = 0;						\
		v.nsamplesTB = 0;				    \
		v.inv_sqrt_nsamples = 0;	        \

#define CALCULATOR_RMS_PV_CLA_V2_MARCO(v)                                                   \
    if(v.nsamples >= v.nsamplesTB)                                                          \
    {                                                                                       \
        v.inv_sqrt_nsamples = __meisqrtf32(v.nsamples);                                     \
        v.VabG_rms = __meinvf32(__meisqrtf32(v.VabG_sum_rms))*v.inv_sqrt_nsamples;          \
        v.VcbG_rms = __meinvf32(__meisqrtf32(v.VcbG_sum_rms))*v.inv_sqrt_nsamples;          \
        v.IaInv_rms = __meinvf32(__meisqrtf32(v.IaInv_sum_rms))*v.inv_sqrt_nsamples;        \
        v.IbInv_rms = __meinvf32(__meisqrtf32(v.IbInv_sum_rms))*v.inv_sqrt_nsamples;        \
        v.IcInv_rms = __meinvf32(__meisqrtf32(v.IcInv_sum_rms))*v.inv_sqrt_nsamples;        \
        v.VaG_rms = __meinvf32(__meisqrtf32(v.VaG_sum_rms))*v.inv_sqrt_nsamples;            \
        v.VbG_rms = __meinvf32(__meisqrtf32(v.VbG_sum_rms))*v.inv_sqrt_nsamples;            \
        v.VcG_rms = __meinvf32(__meisqrtf32(v.VcG_sum_rms))*v.inv_sqrt_nsamples;            \
                                                                                            \
        v.VabG_sum_rms = 0;                                                                 \
        v.VcbG_sum_rms = 0;                                                                 \
        v.IaInv_sum_rms = 0;                                                                \
        v.IbInv_sum_rms = 0;                                                                \
        v.IcInv_sum_rms = 0;                                                                \
        v.VaG_sum_rms = 0;                                                                  \
        v.VbG_sum_rms = 0;                                                                  \
        v.VcG_sum_rms = 0;                                                                  \
                                                                                            \
        v.nsamples=0;                                                                       \
      }                                                                                     \
    else                                                                                    \
    {                                                                                       \
        v.nsamples++;                                                                       \
        v.VabG_sum_rms = v.VabG_sum_rms+(v.VabG*v.VabG);                                    \
        v.VcbG_sum_rms = v.VcbG_sum_rms+(v.VcbG*v.VcbG);                                    \
        v.IaInv_sum_rms = v.IaInv_sum_rms+(v.IaInv*v.IaInv);                                \
        v.IbInv_sum_rms = v.IbInv_sum_rms+(v.IbInv*v.IbInv);                                \
        v.IcInv_sum_rms = v.IcInv_sum_rms+(v.IcInv*v.IcInv);                                \
        v.VaG_sum_rms = v.VaG_sum_rms+(v.VaG*v.VaG);                                        \
        v.VbG_sum_rms = v.VbG_sum_rms+(v.VbG*v.VbG);                                        \
        v.VcG_sum_rms = v.VcG_sum_rms+(v.VcG*v.VcG);                                        \
    }

#endif /* _CALCULATOR_RMS_H_ */
