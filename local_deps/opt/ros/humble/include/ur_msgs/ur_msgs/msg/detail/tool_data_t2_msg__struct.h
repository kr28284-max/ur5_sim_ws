// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_H_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/ToolDataT2Msg in the package ur_msgs.
/**
  * Measured output of connector T2 (Tool Flange V2, PolyScope X 10.15 or later).
  * The GPIO controller publishes this only while the robot reports that connector T2 is present.
  * Both fields are measurements, not the commanded setpoint. They are NaN when the controller
  * did not accept the T2 RTDE fields.
 */
typedef struct ur_msgs__msg__ToolDataT2Msg
{
  float tool_output_voltage;
  float tool_current;
} ur_msgs__msg__ToolDataT2Msg;

// Struct for a sequence of ur_msgs__msg__ToolDataT2Msg.
typedef struct ur_msgs__msg__ToolDataT2Msg__Sequence
{
  ur_msgs__msg__ToolDataT2Msg * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ur_msgs__msg__ToolDataT2Msg__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_H_
