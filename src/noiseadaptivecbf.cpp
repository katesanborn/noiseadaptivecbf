//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: noiseadaptivecbf.cpp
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
#include "noiseadaptivecbf.h"
#include <math.h>

extern "C"
{

#include "rt_nonfinite.h"

}

#include "rtwtypes.h"
#include "noiseadaptivecbf_types.h"

// Block signals (default storage)
B_noiseadaptivecbf_T noiseadaptivecbf_B;

// Block states (default storage)
DW_noiseadaptivecbf_T noiseadaptivecbf_DW;

// Real-time model
RT_MODEL_noiseadaptivecbf_T noiseadaptivecbf_M_ = RT_MODEL_noiseadaptivecbf_T();
RT_MODEL_noiseadaptivecbf_T *const noiseadaptivecbf_M = &noiseadaptivecbf_M_;

// Model step function
void noiseadaptivecbf_step(void)
{
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 rtb_BusAssignment;
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 rtb_BusAssignment2;
  SL_Bus_noiseadaptivecbf_std_msgs_Float64 rtb_SourceBlock_o2_f_0;
  SL_Bus_noiseadaptivecbf_std_msgs_Int16 rtb_BusAssignment1;
  real_T rtb_Product;
  real_T rtb_u15limit;
  boolean_T b_varargout_1;

  // Outputs for Atomic SubSystem: '<Root>/Subscribe4'
  // MATLABSystem: '<S12>/SourceBlock'
  b_varargout_1 = Sub_noiseadaptivecbf_44.getLatestMessage
    (&noiseadaptivecbf_B.rtb_SourceBlock_o2_mb);

  // Outputs for Enabled SubSystem: '<S12>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S18>/Enable'

  // Start for MATLABSystem: '<S12>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S18>/In1'
    noiseadaptivecbf_B.In1 = noiseadaptivecbf_B.rtb_SourceBlock_o2_mb;
  }

  // End of Start for MATLABSystem: '<S12>/SourceBlock'
  // End of Outputs for SubSystem: '<S12>/Enabled Subsystem'
  // End of Outputs for SubSystem: '<Root>/Subscribe4'

  // MATLABSystem: '<Root>/Get Parameter1'
  ParamGet_noiseadaptivecbf_19.get_parameter(&rtb_Product);

  // Product: '<S13>/Product' incorporates:
  //   Constant: '<S13>/gain'
  //   DotProduct: '<S13>/Dot Product'
  //   MATLAB Function: '<Root>/MATLAB Function'
  //   MATLABSystem: '<Root>/Get Parameter1'
  //   S-Function (sdspdiag2): '<S13>/Extract Diagonal'
  //   Sqrt: '<S13>/Square Root'
  //
  rtb_Product *= (sqrt(noiseadaptivecbf_B.In1.Data[0]) * 0.05 + sqrt
                  (noiseadaptivecbf_B.In1.Data[4]) * 0.1) + sqrt
    (noiseadaptivecbf_B.In1.Data[8]) * 0.5;

  // Outputs for Atomic SubSystem: '<Root>/Subscribe1'
  // MATLABSystem: '<S9>/SourceBlock'
  b_varargout_1 = Sub_noiseadaptivecbf_2.getLatestMessage
    (&rtb_SourceBlock_o2_f_0);

  // Outputs for Enabled SubSystem: '<S9>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S15>/Enable'

  // Start for MATLABSystem: '<S9>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S15>/In1'
    noiseadaptivecbf_B.In1_j = rtb_SourceBlock_o2_f_0;
  }

  // End of Start for MATLABSystem: '<S9>/SourceBlock'
  // End of Outputs for SubSystem: '<S9>/Enabled Subsystem'
  // End of Outputs for SubSystem: '<Root>/Subscribe1'

  // Outputs for Atomic SubSystem: '<Root>/Subscribe'
  // MATLABSystem: '<S8>/SourceBlock'
  b_varargout_1 = Sub_noiseadaptivecbf_1.getLatestMessage
    (&rtb_SourceBlock_o2_f_0);

  // Outputs for Enabled SubSystem: '<S8>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S14>/Enable'

  // Start for MATLABSystem: '<S8>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S14>/In1'
    noiseadaptivecbf_B.In1_m = rtb_SourceBlock_o2_f_0;
  }

  // End of Start for MATLABSystem: '<S8>/SourceBlock'
  // End of Outputs for SubSystem: '<S8>/Enabled Subsystem'
  // End of Outputs for SubSystem: '<Root>/Subscribe'

  // Outputs for Atomic SubSystem: '<Root>/Subscribe2'
  // MATLABSystem: '<S10>/SourceBlock'
  b_varargout_1 = Sub_noiseadaptivecbf_38.getLatestMessage
    (&rtb_SourceBlock_o2_f_0);

  // Outputs for Enabled SubSystem: '<S10>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S16>/Enable'

  // Start for MATLABSystem: '<S10>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S16>/In1'
    noiseadaptivecbf_B.In1_c = rtb_SourceBlock_o2_f_0;
  }

  // End of Start for MATLABSystem: '<S10>/SourceBlock'
  // End of Outputs for SubSystem: '<S10>/Enabled Subsystem'
  // End of Outputs for SubSystem: '<Root>/Subscribe2'

  // Outputs for Atomic SubSystem: '<Root>/Subscribe3'
  // MATLABSystem: '<S11>/SourceBlock'
  b_varargout_1 = Sub_noiseadaptivecbf_41.getLatestMessage
    (&rtb_SourceBlock_o2_f_0);

  // Outputs for Enabled SubSystem: '<S11>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S17>/Enable'

  // Start for MATLABSystem: '<S11>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S17>/In1'
    noiseadaptivecbf_B.In1_p = rtb_SourceBlock_o2_f_0;
  }

  // End of Start for MATLABSystem: '<S11>/SourceBlock'
  // End of Outputs for SubSystem: '<S11>/Enabled Subsystem'
  // End of Outputs for SubSystem: '<Root>/Subscribe3'

  // Sum: '<S13>/Minus' incorporates:
  //   MATLAB Function: '<S13>/MATLAB Function'

  rtb_u15limit = ((noiseadaptivecbf_B.In1_j.Data - (2.0 *
    noiseadaptivecbf_B.In1_m.Data + 15.0)) * 0.1 + noiseadaptivecbf_B.In1_c.Data)
    * 0.5 - rtb_Product;

  // MinMax: '<S13>/Min'
  if ((!(rtb_u15limit <= noiseadaptivecbf_B.In1_p.Data)) && (!rtIsNaN
       (noiseadaptivecbf_B.In1_p.Data))) {
    rtb_u15limit = noiseadaptivecbf_B.In1_p.Data;
  }

  // End of MinMax: '<S13>/Min'

  // Saturate: '<S13>/-3//1.5 limit'
  if (rtb_u15limit > 1.5) {
    rtb_u15limit = 1.5;
  } else if (rtb_u15limit < -3.0) {
    rtb_u15limit = -3.0;
  }

  // End of Saturate: '<S13>/-3//1.5 limit'

  // BusAssignment: '<Root>/Bus Assignment' incorporates:
  //   Saturate: '<Root>/Saturation'

  rtb_BusAssignment.Data = rtb_u15limit;

  // Outputs for Atomic SubSystem: '<Root>/Publish'
  // MATLABSystem: '<S5>/SinkBlock'
  Pub_noiseadaptivecbf_9.publish(&rtb_BusAssignment);

  // End of Outputs for SubSystem: '<Root>/Publish'

  // BusAssignment: '<Root>/Bus Assignment1' incorporates:
  //   DataTypeConversion: '<Root>/Data Type Conversion'
  //   RelationalOperator: '<S13>/Relational Operator'

  rtb_BusAssignment1.Data = (rtb_u15limit != noiseadaptivecbf_B.In1_p.Data);

  // Outputs for Atomic SubSystem: '<Root>/Publish1'
  // MATLABSystem: '<S6>/SinkBlock'
  Pub_noiseadaptivecbf_49.publish(&rtb_BusAssignment1);

  // End of Outputs for SubSystem: '<Root>/Publish1'

  // BusAssignment: '<Root>/Bus Assignment2'
  rtb_BusAssignment2.Data = rtb_Product;

  // Outputs for Atomic SubSystem: '<Root>/Publish2'
  // MATLABSystem: '<S7>/SinkBlock'
  Pub_noiseadaptivecbf_52.publish(&rtb_BusAssignment2);

  // End of Outputs for SubSystem: '<Root>/Publish2'
}

// Model initialize function
void noiseadaptivecbf_initialize(void)
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  {
    int32_T i;
    char_T b_zeroDelimTopic_2[14];
    char_T b_zeroDelimTopic_0[10];
    char_T b_zeroDelimTopic[9];
    char_T b_zeroDelimTopic_1[8];
    char_T b_zeroDelimName[5];
    static const char_T b_zeroDelimTopic_3[9] = "p_matrix";
    static const char_T b_zeroDelimTopic_4[10] = "cmd_accel";
    static const char_T b_zeroDelimTopic_5[34] =
      "noiseadaptivecbf_debug/cbf_active";
    static const char_T b_zeroDelimTopic_6[46] =
      "noiseadaptivecbf_debug/uncertainty_adjustment";
    static const char_T b_zeroDelimTopic_7[10] = "lead_dist";
    static const char_T b_zeroDelimTopic_8[16] = "car/state/vel_x";
    static const char_T b_zeroDelimTopic_9[8] = "rel_vel";
    static const char_T b_zeroDelimTopic_a[14] = "cmd_accel_pre";
    static const char_T b_zeroDelimName_0[5] = "beta";

    // SystemInitialize for Atomic SubSystem: '<Root>/Subscribe4'
    // Start for MATLABSystem: '<S12>/SourceBlock'
    noiseadaptivecbf_DW.obj_d.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_d.isInitialized = 1;
    for (i = 0; i < 9; i++) {
      b_zeroDelimTopic[i] = b_zeroDelimTopic_3[i];
    }

    Sub_noiseadaptivecbf_44.createSubscriber(&b_zeroDelimTopic[0], 1);
    noiseadaptivecbf_DW.obj_d.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S12>/SourceBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Subscribe4'

    // SystemInitialize for Atomic SubSystem: '<Root>/Publish'
    // Start for MATLABSystem: '<S5>/SinkBlock'
    noiseadaptivecbf_DW.obj_n.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_n.isInitialized = 1;
    for (i = 0; i < 10; i++) {
      b_zeroDelimTopic_0[i] = b_zeroDelimTopic_4[i];
    }

    Pub_noiseadaptivecbf_9.createPublisher(&b_zeroDelimTopic_0[0], 1);
    noiseadaptivecbf_DW.obj_n.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S5>/SinkBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Publish'

    // SystemInitialize for Atomic SubSystem: '<Root>/Publish1'
    // Start for MATLABSystem: '<S6>/SinkBlock'
    noiseadaptivecbf_DW.obj_al.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_al.isInitialized = 1;
    for (i = 0; i < 34; i++) {
      noiseadaptivecbf_B.b_zeroDelimTopic_c[i] = b_zeroDelimTopic_5[i];
    }

    Pub_noiseadaptivecbf_49.createPublisher
      (&noiseadaptivecbf_B.b_zeroDelimTopic_c[0], 1);
    noiseadaptivecbf_DW.obj_al.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S6>/SinkBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Publish1'

    // SystemInitialize for Atomic SubSystem: '<Root>/Publish2'
    // Start for MATLABSystem: '<S7>/SinkBlock'
    noiseadaptivecbf_DW.obj_a.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_a.isInitialized = 1;
    for (i = 0; i < 46; i++) {
      noiseadaptivecbf_B.b_zeroDelimTopic[i] = b_zeroDelimTopic_6[i];
    }

    Pub_noiseadaptivecbf_52.createPublisher
      (&noiseadaptivecbf_B.b_zeroDelimTopic[0], 1);
    noiseadaptivecbf_DW.obj_a.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S7>/SinkBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Publish2'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subscribe1'
    // Start for MATLABSystem: '<S9>/SourceBlock'
    noiseadaptivecbf_DW.obj_g.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_g.isInitialized = 1;
    for (i = 0; i < 10; i++) {
      b_zeroDelimTopic_0[i] = b_zeroDelimTopic_7[i];
    }

    Sub_noiseadaptivecbf_2.createSubscriber(&b_zeroDelimTopic_0[0], 1);
    noiseadaptivecbf_DW.obj_g.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S9>/SourceBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Subscribe1'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subscribe'
    // Start for MATLABSystem: '<S8>/SourceBlock'
    noiseadaptivecbf_DW.obj_nf.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_nf.isInitialized = 1;
    for (i = 0; i < 16; i++) {
      noiseadaptivecbf_B.b_zeroDelimTopic_k[i] = b_zeroDelimTopic_8[i];
    }

    Sub_noiseadaptivecbf_1.createSubscriber
      (&noiseadaptivecbf_B.b_zeroDelimTopic_k[0], 1);
    noiseadaptivecbf_DW.obj_nf.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S8>/SourceBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Subscribe'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subscribe2'
    // Start for MATLABSystem: '<S10>/SourceBlock'
    noiseadaptivecbf_DW.obj_h.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_h.isInitialized = 1;
    for (i = 0; i < 8; i++) {
      b_zeroDelimTopic_1[i] = b_zeroDelimTopic_9[i];
    }

    Sub_noiseadaptivecbf_38.createSubscriber(&b_zeroDelimTopic_1[0], 1);
    noiseadaptivecbf_DW.obj_h.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S10>/SourceBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Subscribe2'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subscribe3'
    // Start for MATLABSystem: '<S11>/SourceBlock'
    noiseadaptivecbf_DW.obj_l.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj_l.isInitialized = 1;
    for (i = 0; i < 14; i++) {
      b_zeroDelimTopic_2[i] = b_zeroDelimTopic_a[i];
    }

    Sub_noiseadaptivecbf_41.createSubscriber(&b_zeroDelimTopic_2[0], 1);
    noiseadaptivecbf_DW.obj_l.isSetupComplete = true;

    // End of Start for MATLABSystem: '<S11>/SourceBlock'
    // End of SystemInitialize for SubSystem: '<Root>/Subscribe3'

    // Start for MATLABSystem: '<Root>/Get Parameter1'
    noiseadaptivecbf_DW.obj.matlabCodegenIsDeleted = false;
    noiseadaptivecbf_DW.obj.isInitialized = 1;
    for (i = 0; i < 5; i++) {
      b_zeroDelimName[i] = b_zeroDelimName_0[i];
    }

    ParamGet_noiseadaptivecbf_19.initialize(&b_zeroDelimName[0]);
    ParamGet_noiseadaptivecbf_19.initialize_error_codes(0, 1, 2, 3);
    ParamGet_noiseadaptivecbf_19.set_initial_value(2.0);
    noiseadaptivecbf_DW.obj.isSetupComplete = true;

    // End of Start for MATLABSystem: '<Root>/Get Parameter1'
  }
}

// Model terminate function
void noiseadaptivecbf_terminate(void)
{
  // Terminate for Atomic SubSystem: '<Root>/Subscribe4'
  // Terminate for MATLABSystem: '<S12>/SourceBlock'
  if (!noiseadaptivecbf_DW.obj_d.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S12>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subscribe4'

  // Terminate for MATLABSystem: '<Root>/Get Parameter1'
  if (!noiseadaptivecbf_DW.obj.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<Root>/Get Parameter1'

  // Terminate for Atomic SubSystem: '<Root>/Subscribe1'
  // Terminate for MATLABSystem: '<S9>/SourceBlock'
  if (!noiseadaptivecbf_DW.obj_g.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S9>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subscribe1'

  // Terminate for Atomic SubSystem: '<Root>/Subscribe'
  // Terminate for MATLABSystem: '<S8>/SourceBlock'
  if (!noiseadaptivecbf_DW.obj_nf.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_nf.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S8>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subscribe'

  // Terminate for Atomic SubSystem: '<Root>/Subscribe2'
  // Terminate for MATLABSystem: '<S10>/SourceBlock'
  if (!noiseadaptivecbf_DW.obj_h.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_h.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S10>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subscribe2'

  // Terminate for Atomic SubSystem: '<Root>/Subscribe3'
  // Terminate for MATLABSystem: '<S11>/SourceBlock'
  if (!noiseadaptivecbf_DW.obj_l.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_l.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S11>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subscribe3'

  // Terminate for Atomic SubSystem: '<Root>/Publish'
  // Terminate for MATLABSystem: '<S5>/SinkBlock'
  if (!noiseadaptivecbf_DW.obj_n.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_n.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S5>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Publish'

  // Terminate for Atomic SubSystem: '<Root>/Publish1'
  // Terminate for MATLABSystem: '<S6>/SinkBlock'
  if (!noiseadaptivecbf_DW.obj_al.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_al.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S6>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Publish1'

  // Terminate for Atomic SubSystem: '<Root>/Publish2'
  // Terminate for MATLABSystem: '<S7>/SinkBlock'
  if (!noiseadaptivecbf_DW.obj_a.matlabCodegenIsDeleted) {
    noiseadaptivecbf_DW.obj_a.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S7>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Publish2'
}

const char_T* RT_MODEL_noiseadaptivecbf_T::getErrorStatus() const
{
  return (errorStatus);
}

void RT_MODEL_noiseadaptivecbf_T::setErrorStatus(const char_T* const volatile
  aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

//
// File trailer for generated code.
//
// [EOF]
//
