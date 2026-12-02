// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__TRAITS_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "ur_msgs/msg/detail/tool_data_t2_msg__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace ur_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const ToolDataT2Msg & msg,
  std::ostream & out)
{
  out << "{";
  // member: tool_output_voltage
  {
    out << "tool_output_voltage: ";
    rosidl_generator_traits::value_to_yaml(msg.tool_output_voltage, out);
    out << ", ";
  }

  // member: tool_current
  {
    out << "tool_current: ";
    rosidl_generator_traits::value_to_yaml(msg.tool_current, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ToolDataT2Msg & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: tool_output_voltage
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tool_output_voltage: ";
    rosidl_generator_traits::value_to_yaml(msg.tool_output_voltage, out);
    out << "\n";
  }

  // member: tool_current
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tool_current: ";
    rosidl_generator_traits::value_to_yaml(msg.tool_current, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ToolDataT2Msg & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace ur_msgs

namespace rosidl_generator_traits
{

[[deprecated("use ur_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const ur_msgs::msg::ToolDataT2Msg & msg,
  std::ostream & out, size_t indentation = 0)
{
  ur_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use ur_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const ur_msgs::msg::ToolDataT2Msg & msg)
{
  return ur_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<ur_msgs::msg::ToolDataT2Msg>()
{
  return "ur_msgs::msg::ToolDataT2Msg";
}

template<>
inline const char * name<ur_msgs::msg::ToolDataT2Msg>()
{
  return "ur_msgs/msg/ToolDataT2Msg";
}

template<>
struct has_fixed_size<ur_msgs::msg::ToolDataT2Msg>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<ur_msgs::msg::ToolDataT2Msg>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<ur_msgs::msg::ToolDataT2Msg>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__TRAITS_HPP_
