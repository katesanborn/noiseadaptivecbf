#include "slros_initialize.h"

ros::NodeHandle * SLROSNodePtr;
const std::string SLROSNodeName = "noiseadaptivecbf";

// For Block noiseadaptivecbf/Subscribe
SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_1;

// For Block noiseadaptivecbf/Subscribe1
SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_2;

// For Block noiseadaptivecbf/Subscribe2
SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_38;

// For Block noiseadaptivecbf/Subscribe3
SimulinkSubscriber<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Sub_noiseadaptivecbf_41;

// For Block noiseadaptivecbf/Subscribe4
SimulinkSubscriber<std_msgs::Float64MultiArray, SL_Bus_noiseadaptivecbf_std_msgs_Float64MultiArray> Sub_noiseadaptivecbf_44;

// For Block noiseadaptivecbf/Publish
SimulinkPublisher<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Pub_noiseadaptivecbf_9;

// For Block noiseadaptivecbf/Publish1
SimulinkPublisher<std_msgs::Int16, SL_Bus_noiseadaptivecbf_std_msgs_Int16> Pub_noiseadaptivecbf_49;

// For Block noiseadaptivecbf/Publish2
SimulinkPublisher<std_msgs::Float64, SL_Bus_noiseadaptivecbf_std_msgs_Float64> Pub_noiseadaptivecbf_52;

// For Block noiseadaptivecbf/Get Parameter1
SimulinkParameterGetter<real64_T, double> ParamGet_noiseadaptivecbf_19;

void slros_node_init(int argc, char** argv)
{
  ros::init(argc, argv, SLROSNodeName);
  SLROSNodePtr = new ros::NodeHandle();
}

