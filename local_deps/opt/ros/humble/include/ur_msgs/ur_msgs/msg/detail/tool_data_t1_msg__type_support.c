// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "ur_msgs/msg/detail/tool_data_t1_msg__rosidl_typesupport_introspection_c.h"
#include "ur_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "ur_msgs/msg/detail/tool_data_t1_msg__functions.h"
#include "ur_msgs/msg/detail/tool_data_t1_msg__struct.h"


// Include directives for member types
// Member `configurable_digital_in_states`
// Member `smart_panel_digital_in_states`
// Member `digital_out_states`
#include "ur_msgs/msg/digital.h"
// Member `configurable_digital_in_states`
// Member `smart_panel_digital_in_states`
// Member `digital_out_states`
#include "ur_msgs/msg/detail/digital__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  ur_msgs__msg__ToolDataT1Msg__init(message_memory);
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_fini_function(void * message_memory)
{
  ur_msgs__msg__ToolDataT1Msg__fini(message_memory);
}

size_t ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__configurable_digital_in_states(
  const void * untyped_member)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return member->size;
}

const void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__configurable_digital_in_states(
  const void * untyped_member, size_t index)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__configurable_digital_in_states(
  void * untyped_member, size_t index)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__configurable_digital_in_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const ur_msgs__msg__Digital * item =
    ((const ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__configurable_digital_in_states(untyped_member, index));
  ur_msgs__msg__Digital * value =
    (ur_msgs__msg__Digital *)(untyped_value);
  *value = *item;
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__configurable_digital_in_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  ur_msgs__msg__Digital * item =
    ((ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__configurable_digital_in_states(untyped_member, index));
  const ur_msgs__msg__Digital * value =
    (const ur_msgs__msg__Digital *)(untyped_value);
  *item = *value;
}

bool ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__configurable_digital_in_states(
  void * untyped_member, size_t size)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  ur_msgs__msg__Digital__Sequence__fini(member);
  return ur_msgs__msg__Digital__Sequence__init(member, size);
}

size_t ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__smart_panel_digital_in_states(
  const void * untyped_member)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return member->size;
}

const void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__smart_panel_digital_in_states(
  const void * untyped_member, size_t index)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__smart_panel_digital_in_states(
  void * untyped_member, size_t index)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__smart_panel_digital_in_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const ur_msgs__msg__Digital * item =
    ((const ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__smart_panel_digital_in_states(untyped_member, index));
  ur_msgs__msg__Digital * value =
    (ur_msgs__msg__Digital *)(untyped_value);
  *value = *item;
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__smart_panel_digital_in_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  ur_msgs__msg__Digital * item =
    ((ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__smart_panel_digital_in_states(untyped_member, index));
  const ur_msgs__msg__Digital * value =
    (const ur_msgs__msg__Digital *)(untyped_value);
  *item = *value;
}

bool ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__smart_panel_digital_in_states(
  void * untyped_member, size_t size)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  ur_msgs__msg__Digital__Sequence__fini(member);
  return ur_msgs__msg__Digital__Sequence__init(member, size);
}

size_t ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__digital_out_states(
  const void * untyped_member)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return member->size;
}

const void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__digital_out_states(
  const void * untyped_member, size_t index)
{
  const ur_msgs__msg__Digital__Sequence * member =
    (const ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void * ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__digital_out_states(
  void * untyped_member, size_t index)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  return &member->data[index];
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__digital_out_states(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const ur_msgs__msg__Digital * item =
    ((const ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__digital_out_states(untyped_member, index));
  ur_msgs__msg__Digital * value =
    (ur_msgs__msg__Digital *)(untyped_value);
  *value = *item;
}

void ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__digital_out_states(
  void * untyped_member, size_t index, const void * untyped_value)
{
  ur_msgs__msg__Digital * item =
    ((ur_msgs__msg__Digital *)
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__digital_out_states(untyped_member, index));
  const ur_msgs__msg__Digital * value =
    (const ur_msgs__msg__Digital *)(untyped_value);
  *item = *value;
}

bool ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__digital_out_states(
  void * untyped_member, size_t size)
{
  ur_msgs__msg__Digital__Sequence * member =
    (ur_msgs__msg__Digital__Sequence *)(untyped_member);
  ur_msgs__msg__Digital__Sequence__fini(member);
  return ur_msgs__msg__Digital__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_member_array[4] = {
  {
    "configurable_digital_in_states",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs__msg__ToolDataT1Msg, configurable_digital_in_states),  // bytes offset in struct
    NULL,  // default value
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__configurable_digital_in_states,  // size() function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__configurable_digital_in_states,  // get_const(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__configurable_digital_in_states,  // get(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__configurable_digital_in_states,  // fetch(index, &value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__configurable_digital_in_states,  // assign(index, value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__configurable_digital_in_states  // resize(index) function pointer
  },
  {
    "smart_panel_digital_in_states",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs__msg__ToolDataT1Msg, smart_panel_digital_in_states),  // bytes offset in struct
    NULL,  // default value
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__smart_panel_digital_in_states,  // size() function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__smart_panel_digital_in_states,  // get_const(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__smart_panel_digital_in_states,  // get(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__smart_panel_digital_in_states,  // fetch(index, &value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__smart_panel_digital_in_states,  // assign(index, value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__smart_panel_digital_in_states  // resize(index) function pointer
  },
  {
    "digital_out_states",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs__msg__ToolDataT1Msg, digital_out_states),  // bytes offset in struct
    NULL,  // default value
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__size_function__ToolDataT1Msg__digital_out_states,  // size() function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_const_function__ToolDataT1Msg__digital_out_states,  // get_const(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__get_function__ToolDataT1Msg__digital_out_states,  // get(index) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__fetch_function__ToolDataT1Msg__digital_out_states,  // fetch(index, &value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__assign_function__ToolDataT1Msg__digital_out_states,  // assign(index, value) function pointer
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__resize_function__ToolDataT1Msg__digital_out_states  // resize(index) function pointer
  },
  {
    "smart_panel_connected",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(ur_msgs__msg__ToolDataT1Msg, smart_panel_connected),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_members = {
  "ur_msgs__msg",  // message namespace
  "ToolDataT1Msg",  // message name
  4,  // number of fields
  sizeof(ur_msgs__msg__ToolDataT1Msg),
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_member_array,  // message members
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_init_function,  // function to initialize message memory (memory has to be allocated)
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_type_support_handle = {
  0,
  &ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_ur_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ur_msgs, msg, ToolDataT1Msg)() {
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ur_msgs, msg, Digital)();
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ur_msgs, msg, Digital)();
  ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, ur_msgs, msg, Digital)();
  if (!ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_type_support_handle.typesupport_identifier) {
    ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &ur_msgs__msg__ToolDataT1Msg__rosidl_typesupport_introspection_c__ToolDataT1Msg_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
