// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__BUILDER_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "ur_msgs/msg/detail/tool_data_t2_msg__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace ur_msgs
{

namespace msg
{

namespace builder
{

class Init_ToolDataT2Msg_tool_current
{
public:
  explicit Init_ToolDataT2Msg_tool_current(::ur_msgs::msg::ToolDataT2Msg & msg)
  : msg_(msg)
  {}
  ::ur_msgs::msg::ToolDataT2Msg tool_current(::ur_msgs::msg::ToolDataT2Msg::_tool_current_type arg)
  {
    msg_.tool_current = std::move(arg);
    return std::move(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT2Msg msg_;
};

class Init_ToolDataT2Msg_tool_output_voltage
{
public:
  Init_ToolDataT2Msg_tool_output_voltage()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ToolDataT2Msg_tool_current tool_output_voltage(::ur_msgs::msg::ToolDataT2Msg::_tool_output_voltage_type arg)
  {
    msg_.tool_output_voltage = std::move(arg);
    return Init_ToolDataT2Msg_tool_current(msg_);
  }

private:
  ::ur_msgs::msg::ToolDataT2Msg msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::ur_msgs::msg::ToolDataT2Msg>()
{
  return ur_msgs::msg::builder::Init_ToolDataT2Msg_tool_output_voltage();
}

}  // namespace ur_msgs

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__BUILDER_HPP_
