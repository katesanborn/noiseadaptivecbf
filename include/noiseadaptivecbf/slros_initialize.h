#ifndef _SLROS_INITIALIZE_H_
#define _SLROS_INITIALIZE_H_

#include "slros_busmsg_conversion.h"
#include "slros_generic.h"
#include "noiseadaptivecbf_types.h"

extern ros::NodeHandle * SLROSNodePtr;
extern const std::string SLROSNodeName;

// For Block noiseadaptivecbf/Subscribe
extern SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_1;

// For Block noiseadaptivecbf/Subscribe1
extern SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_2;

// For Block noiseadaptivecbf/Subscribe2
extern SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_38;

// For Block noiseadaptivecbf/Subscribe3
extern SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_41;

// For Block noiseadaptivecbf/Subscribe4
extern SimulinkSubscriber<std_msgs::Float64MultiArray, SL_Bus_noiseadaptivecbf_std_msgs_Float64MultiArray> Sub_noiseadaptivecbf_44;

// For Block noiseadaptivecbf/Publish
extern SimulinkPublisher<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Pub_noiseadaptivecbf_9;

// For Block noiseadaptivecbf/Publish1
extern SimulinkPublisher<std_msgs::Int16, SL_Bus_noiseadaptivecbf_std_msgs_Int16> Pub_noiseadaptivecbf_49;

// For Block noiseadaptivecbf/Publish2
extern SimulinkPublisher<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Pub_noiseadaptivecbf_52;

// For Block noiseadaptivecbf/Get Parameter1
extern SimulinkParameterGetter<real64_T, double> ParamGet_noiseadaptivecbf_19;

void slros_node_init(int argc, char** argv);

#endif
