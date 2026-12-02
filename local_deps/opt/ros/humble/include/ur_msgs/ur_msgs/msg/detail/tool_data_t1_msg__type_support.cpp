// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "ur_msgs/msg/detail/tool_data_t1_msg__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace ur_msgs
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void ToolDataT1Msg_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) ur_msgs::msg::ToolDataT1Msg(_init);
}

void ToolDataT1Msg_fini_function(void * message_memory)
{
  auto typed_message = static_cast<ur_msgs::msg::ToolDataT1Msg *>(message_memory);
  typed_message->~ToolDataT1Msg();
}

size_t size_function__ToolDataT1Msg__configurable_digital_in_states(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return member->size();
}

const void * get_const_function__ToolDataT1Msg__configurable_digital_in_states(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void * get_function__ToolDataT1Msg__configurable_digital_in_states(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void fetch_function__ToolDataT1Msg__configurable_digital_in_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const ur_msgs::msg::Digital *>(
    get_const_function__ToolDataT1Msg__configurable_digital_in_states(untyped_member, index));
  auto & value = *reinterpret_cast<ur_msgs::msg::Digital *>(untyped_value);
  value = item;
}

void assign_function__ToolDataT1Msg__configurable_digital_in_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<ur_msgs::msg::Digital *>(
    get_function__ToolDataT1Msg__configurable_digital_in_states(untyped_member, index));
  const auto & value = *reinterpret_cast<const ur_msgs::msg::Digital *>(untyped_value);
  item = value;
}

void resize_function__ToolDataT1Msg__configurable_digital_in_states(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  member->resize(size);
}

size_t size_function__ToolDataT1Msg__smart_panel_digital_in_states(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return member->size();
}

const void * get_const_function__ToolDataT1Msg__smart_panel_digital_in_states(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void * get_function__ToolDataT1Msg__smart_panel_digital_in_states(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void fetch_function__ToolDataT1Msg__smart_panel_digital_in_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const ur_msgs::msg::Digital *>(
    get_const_function__ToolDataT1Msg__smart_panel_digital_in_states(untyped_member, index));
  auto & value = *reinterpret_cast<ur_msgs::msg::Digital *>(untyped_value);
  value = item;
}

void assign_function__ToolDataT1Msg__smart_panel_digital_in_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<ur_msgs::msg::Digital *>(
    get_function__ToolDataT1Msg__smart_panel_digital_in_states(untyped_member, index));
  const auto & value = *reinterpret_cast<const ur_msgs::msg::Digital *>(untyped_value);
  item = value;
}

void resize_function__ToolDataT1Msg__smart_panel_digital_in_states(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  member->resize(size);
}

size_t size_function__ToolDataT1Msg__digital_out_states(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return member->size();
}

const void * get_const_function__ToolDataT1Msg__digital_out_states(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void * get_function__ToolDataT1Msg__digital_out_states(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  return &member[index];
}

void fetch_function__ToolDataT1Msg__digital_out_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const ur_msgs::msg::Digital *>(
    get_const_function__ToolDataT1Msg__digital_out_states(untyped_member, index));
  auto & value = *reinterpret_cast<ur_msgs::msg::Digital *>(untyped_value);
  value = item;
}

void assign_function__ToolDataT1Msg__digital_out_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<ur_msgs::msg::Digital *>(
    get_function__ToolDataT1Msg__digital_out_states(untyped_member, index));
  const auto & value = *reinterpret_cast<const ur_msgs::msg::Digital *>(untyped_value);
  item = value;
}

void resize_function__ToolDataT1Msg__digital_out_states(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<ur_msgs::msg::Digital> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember ToolDataT1Msg_message_member_array[4] = {
  {
    "configurable_digital_in_states",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<ur_msgs::msg::Digital>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs::msg::ToolDataT1Msg, configurable_digital_in_states),  // bytes offset in struct
    nullptr,  // default value
    size_function__ToolDataT1Msg__configurable_digital_in_states,  // size() function pointer
    get_const_function__ToolDataT1Msg__configurable_digital_in_states,  // get_const(index) function pointer
    get_function__ToolDataT1Msg__configurable_digital_in_states,  // get(index) function pointer
    fetch_function__ToolDataT1Msg__configurable_digital_in_states,  // fetch(index, &value) function pointer
    assign_function__ToolDataT1Msg__configurable_digital_in_states,  // assign(index, value) function pointer
    resize_function__ToolDataT1Msg__configurable_digital_in_states  // resize(index) function pointer
  },
  {
    "smart_panel_digital_in_states",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<ur_msgs::msg::Digital>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs::msg::ToolDataT1Msg, smart_panel_digital_in_states),  // bytes offset in struct
    nullptr,  // default value
    size_function__ToolDataT1Msg__smart_panel_digital_in_states,  // size() function pointer
    get_const_function__ToolDataT1Msg__smart_panel_digital_in_states,  // get_const(index) function pointer
    get_function__ToolDataT1Msg__smart_panel_digital_in_states,  // get(index) function pointer
    fetch_function__ToolDataT1Msg__smart_panel_digital_in_states,  // fetch(index, &value) function pointer
    assign_function__ToolDataT1Msg__smart_panel_digital_in_states,  // assign(index, value) function pointer
    resize_function__ToolDataT1Msg__smart_panel_digital_in_states  // resize(index) function pointer
  },
  {
    "digital_out_states",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<ur_msgs::msg::Digital>(),  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs::msg::ToolDataT1Msg, digital_out_states),  // bytes offset in struct
    nullptr,  // default value
    size_function__ToolDataT1Msg__digital_out_states,  // size() function pointer
    get_const_function__ToolDataT1Msg__digital_out_states,  // get_const(index) function pointer
    get_function__ToolDataT1Msg__digital_out_states,  // get(index) function pointer
    fetch_function__ToolDataT1Msg__digital_out_states,  // fetch(index, &value) function pointer
    assign_function__ToolDataT1Msg__digital_out_states,  // assign(index, value) function pointer
    resize_function__ToolDataT1Msg__digital_out_states  // resize(index) function pointer
  },
  {
    "smart_panel_connected",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs::msg::ToolDataT1Msg, smart_panel_connected),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers ToolDataT1Msg_message_members = {
  "ur_msgs::msg",  // message namespace
  "ToolDataT1Msg",  // message name
  4,  // number of fields
  sizeof(ur_msgs::msg::ToolDataT1Msg),
  ToolDataT1Msg_message_member_array,  // message members
  ToolDataT1Msg_init_function,  // function to initialize message memory (memory has to be allocated)
  ToolDataT1Msg_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t ToolDataT1Msg_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &ToolDataT1Msg_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace ur_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<ur_msgs::msg::ToolDataT1Msg>()
{
  return &::ur_msgs::msg::rosidl_typesupport_introspection_cpp::ToolDataT1Msg_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, ur_msgs, msg, ToolDataT1Msg)() {
  return &::ur_msgs::msg::rosidl_typesupport_introspection_cpp::ToolDataT1Msg_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
