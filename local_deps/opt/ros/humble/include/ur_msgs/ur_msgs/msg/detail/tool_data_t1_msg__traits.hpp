// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__TRAITS_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "ur_msgs/msg/detail/tool_data_t1_msg__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'configurable_digital_in_states'
// Member 'smart_panel_digital_in_states'
// Member 'digital_out_states'
#include "ur_msgs/msg/detail/digital__traits.hpp"

namespace ur_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const ToolDataT1Msg & msg,
  std::ostream & out)
{
  out << "{";
  // member: configurable_digital_in_states
  {
    if (msg.configurable_digital_in_states.size() == 0) {
      out << "configurable_digital_in_states: []";
    } else {
      out << "configurable_digital_in_states: [";
      size_t pending_items = msg.configurable_digital_in_states.size();
      for (auto item : msg.configurable_digital_in_states) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: smart_panel_digital_in_states
  {
    if (msg.smart_panel_digital_in_states.size() == 0) {
      out << "smart_panel_digital_in_states: []";
    } else {
      out << "smart_panel_digital_in_states: [";
      size_t pending_items = msg.smart_panel_digital_in_states.size();
      for (auto item : msg.smart_panel_digital_in_states) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: digital_out_states
  {
    if (msg.digital_out_states.size() == 0) {
      out << "digital_out_states: []";
    } else {
      out << "digital_out_states: [";
      size_t pending_items = msg.digital_out_states.size();
      for (auto item : msg.digital_out_states) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: smart_panel_connected
  {
    out << "smart_panel_connected: ";
    rosidl_generator_traits::value_to_yaml(msg.smart_panel_connected, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ToolDataT1Msg & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: configurable_digital_in_states
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.configurable_digital_in_states.size() == 0) {
      out << "configurable_digital_in_states: []\n";
    } else {
      out << "configurable_digital_in_states:\n";
      for (auto item : msg.configurable_digital_in_states) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: smart_panel_digital_in_states
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.smart_panel_digital_in_states.size() == 0) {
      out << "smart_panel_digital_in_states: []\n";
    } else {
      out << "smart_panel_digital_in_states:\n";
      for (auto item : msg.smart_panel_digital_in_states) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: digital_out_states
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.digital_out_states.size() == 0) {
      out << "digital_out_states: []\n";
    } else {
      out << "digital_out_states:\n";
      for (auto item : msg.digital_out_states) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: smart_panel_connected
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "smart_panel_connected: ";
    rosidl_generator_traits::value_to_yaml(msg.smart_panel_connected, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ToolDataT1Msg & msg, bool use_flow_style = false)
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
  const ur_msgs::msg::ToolDataT1Msg & msg,
  std::ostream & out, size_t indentation = 0)
{
  ur_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use ur_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const ur_msgs::msg::ToolDataT1Msg & msg)
{
  return ur_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<ur_msgs::msg::ToolDataT1Msg>()
{
  return "ur_msgs::msg::ToolDataT1Msg";
}

template<>
inline const char * name<ur_msgs::msg::ToolDataT1Msg>()
{
  return "ur_msgs/msg/ToolDataT1Msg";
}

template<>
struct has_fixed_size<ur_msgs::msg::ToolDataT1Msg>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<ur_msgs::msg::ToolDataT1Msg>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<ur_msgs::msg::ToolDataT1Msg>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__TRAITS_HPP_
