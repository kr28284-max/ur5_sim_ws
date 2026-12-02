// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_H_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'configurable_digital_in_states'
// Member 'smart_panel_digital_in_states'
// Member 'digital_out_states'
#include "ur_msgs/msg/detail/digital__struct.h"

/// Struct defined in msg/ToolDataT1Msg in the package ur_msgs.
/**
  * This is the tool data for the T1 tool connector (Smart Panel).
  * This is only available on robots with Tool flange V1 (PolyScope X 10.15 or later).
 */
typedef struct ur_msgs__msg__ToolDataT1Msg
{
  ur_msgs__msg__Digital__Sequence configurable_digital_in_states;
  ur_msgs__msg__Digital__Sequence smart_panel_digital_in_states;
  ur_msgs__msg__Digital__Sequence digital_out_states;
  bool smart_panel_connected;
} ur_msgs__msg__ToolDataT1Msg;

// Struct for a sequence of ur_msgs__msg__ToolDataT1Msg.
typedef struct ur_msgs__msg__ToolDataT1Msg__Sequence
{
  ur_msgs__msg__ToolDataT1Msg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ur_msgs__msg__ToolDataT1Msg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_H_
