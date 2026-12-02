// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__BUILDER_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "ur_msgs/msg/detail/tool_data_t1_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace ur_msgs
{

namespace msg
{

namespace builder
{

class Init_ToolDataT1Msg_smart_panel_connected
{
public:
  explicit Init_ToolDataT1Msg_smart_panel_connected(::ur_msgs::msg::ToolDataT1Msg & msg)
  : msg_(msg)
  {}
  ::ur_msgs::msg::ToolDataT1Msg smart_panel_connected(::ur_msgs::msg::ToolDataT1Msg::_smart_panel_connected_type arg)
  {
    msg_.smart_panel_connected = std::move(arg);
    return std::move(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT1Msg msg_;
};

class Init_ToolDataT1Msg_digital_out_states
{
public:
  explicit Init_ToolDataT1Msg_digital_out_states(::ur_msgs::msg::ToolDataT1Msg & msg)
  : msg_(msg)
  {}
  Init_ToolDataT1Msg_smart_panel_connected digital_out_states(::ur_msgs::msg::ToolDataT1Msg::_digital_out_states_type arg)
  {
    msg_.digital_out_states = std::move(arg);
    return Init_ToolDataT1Msg_smart_panel_connected(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT1Msg msg_;
};

class Init_ToolDataT1Msg_smart_panel_digital_in_states
{
public:
  explicit Init_ToolDataT1Msg_smart_panel_digital_in_states(::ur_msgs::msg::ToolDataT1Msg & msg)
  : msg_(msg)
  {}
  Init_ToolDataT1Msg_digital_out_states smart_panel_digital_in_states(::ur_msgs::msg::ToolDataT1Msg::_smart_panel_digital_in_states_type arg)
  {
    msg_.smart_panel_digital_in_states = std::move(arg);
    return Init_ToolDataT1Msg_digital_out_states(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT1Msg msg_;
};

class Init_ToolDataT1Msg_configurable_digital_in_states
{
public:
  Init_ToolDataT1Msg_configurable_digital_in_states()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ToolDataT1Msg_smart_panel_digital_in_states configurable_digital_in_states(::ur_msgs::msg::ToolDataT1Msg::_configurable_digital_in_states_type arg)
  {
    msg_.configurable_digital_in_states = std::move(arg);
    return Init_ToolDataT1Msg_smart_panel_digital_in_states(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT1Msg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::ur_msgs::msg::ToolDataT1Msg>()
{
  return ur_msgs::msg::builder::Init_ToolDataT1Msg_configurable_digital_in_states();
}

}  // namespace ur_msgs

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__BUILDER_HPP_
