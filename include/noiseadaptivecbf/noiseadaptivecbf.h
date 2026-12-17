//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: noiseadaptivecbf.h
//
// Code generated for Simulink model 'noiseadaptivecbf'.
//
// Model version                  : 1.33
// Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
// C/C++ source code generated on : Wed Dec 16 15:55:25 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Generic->Unspecified (assume 32-bit Generic)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef noiseadaptivecbf_h_
#define noiseadaptivecbf_h_
#include "rtwtypes.h"
#include "slros_initialize.h"
#include "noiseadaptivecbf_types.h"

extern "C"
{

#include "rt_nonfinite.h"

}

#include <stddef.h>

// Block signals (default storage)
struct B_noiseadaptivecbf_T {
  SL_Bus_noiseadaptivecbf_std_msgs_Float64MultiArray In1;// '<S18>/In1'
  SL_Bus_noiseadaptivecbf_std_msgs_Float64MultiArray rtb_SourceBlock_o2_mb;
  char_T b_zeroDelimTopic[46];
  char_T b_zeroDelimTopic_c[34];
  char_T b_zeroDelimTopic_k[16];
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 In1_p;// '<S17>/In1'
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 In1_c;// '<S16>/In1'
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 In1_j;// '<S15>/In1'
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 In1_m;// '<S14>/In1'
};

// Block states (default storage) for system '<Root>'
struct DW_noiseadaptivecbf_T {
  ros_slros_internal_block_GetP_T obj; // '<Root>/Get Parameter1'
  ros_slroscpp_internal_block_P_T obj_a;// '<S7>/SinkBlock'
  ros_slroscpp_internal_block_P_T obj_al;// '<S6>/SinkBlock'
  ros_slroscpp_internal_block_P_T obj_n;// '<S5>/SinkBlock'
  ros_slroscpp_internal_block_S_T obj_d;// '<S12>/SourceBlock'
  ros_slroscpp_internal_block_S_T obj_l;// '<S11>/SourceBlock'
  ros_slroscpp_internal_block_S_T obj_h;// '<S10>/SourceBlock'
  ros_slroscpp_internal_block_S_T obj_g;// '<S9>/SourceBlock'
  ros_slroscpp_internal_block_S_T obj_nf;// '<S8>/SourceBlock'
};

// Real-time Model Data Structure
struct tag_RTM_noiseadaptivecbf_T {
  const char_T * volatile errorStatus;
  const char_T* getErrorStatus() const;
  void setErrorStatus(const char_T* const volatile aErrorStatus);
};

// Block signals (default storage)
#ifdef __cplusplus

extern "C"
{

#endif

  extern struct B_noiseadaptivecbf_T noiseadaptivecbf_B;

#ifdef __cplusplus

}

#endif

// Block states (default storage)
extern struct DW_noiseadaptivecbf_T noiseadaptivecbf_DW;

#ifdef __cplusplus

extern "C"
{

#endif

  // Model entry point functions
  extern void noiseadaptivecbf_initialize(void);
  extern void noiseadaptivecbf_step(void);
  extern void noiseadaptivecbf_terminate(void);

#ifdef __cplusplus

}

#endif

// Real-time Model object
#ifdef __cplusplus

extern "C"
{

#endif

  extern RT_MODEL_noiseadaptivecbf_T *const noiseadaptivecbf_M;

#ifdef __cplusplus

}

#endif

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'noiseadaptivecbf'
//  '<S1>'   : 'noiseadaptivecbf/Blank Message'
//  '<S2>'   : 'noiseadaptivecbf/Blank Message1'
//  '<S3>'   : 'noiseadaptivecbf/Blank Message2'
//  '<S4>'   : 'noiseadaptivecbf/MATLAB Function'
//  '<S5>'   : 'noiseadaptivecbf/Publish'
//  '<S6>'   : 'noiseadaptivecbf/Publish1'
//  '<S7>'   : 'noiseadaptivecbf/Publish2'
//  '<S8>'   : 'noiseadaptivecbf/Subscribe'
//  '<S9>'   : 'noiseadaptivecbf/Subscribe1'
//  '<S10>'  : 'noiseadaptivecbf/Subscribe2'
//  '<S11>'  : 'noiseadaptivecbf/Subscribe3'
//  '<S12>'  : 'noiseadaptivecbf/Subscribe4'
//  '<S13>'  : 'noiseadaptivecbf/Subsystem Reference'
//  '<S14>'  : 'noiseadaptivecbf/Subscribe/Enabled Subsystem'
//  '<S15>'  : 'noiseadaptivecbf/Subscribe1/Enabled Subsystem'
//  '<S16>'  : 'noiseadaptivecbf/Subscribe2/Enabled Subsystem'
//  '<S17>'  : 'noiseadaptivecbf/Subscribe3/Enabled Subsystem'
//  '<S18>'  : 'noiseadaptivecbf/Subscribe4/Enabled Subsystem'
//  '<S19>'  : 'noiseadaptivecbf/Subsystem Reference/MATLAB Function'

#endif                                 // noiseadaptivecbf_h_

//
// File trailer for generated code.
//
// [EOF]
//
