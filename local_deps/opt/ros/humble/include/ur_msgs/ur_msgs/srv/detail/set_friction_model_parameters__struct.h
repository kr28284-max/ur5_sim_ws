// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from ur_msgs:srv/SetFrictionModelParameters.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__SRV__DETAIL__SET_FRICTION_MODEL_PARAMETERS__STRUCT_H_
#define UR_MSGS__SRV__DETAIL__SET_FRICTION_MODEL_PARAMETERS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'parameters'
#include "ur_msgs/msg/detail/friction_model_parameters__struct.h"

/// Struct defined in srv/SetFrictionModelParameters in the package ur_msgs.
typedef struct ur_msgs__srv__SetFrictionModelParameters_Request
{
  ur_msgs__msg__FrictionModelParameters parameters;
} ur_msgs__srv__SetFrictionModelParameters_Request;

// Struct for a sequence of ur_msgs__srv__SetFrictionModelParameters_Request.
typedef struct ur_msgs__srv__SetFrictionModelParameters_Request__Sequence
{
  ur_msgs__srv__SetFrictionModelParameters_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ur_msgs__srv__SetFrictionModelParameters_Request__Sequence;


// Constants defined in the message

/// Struct defined in srv/SetFrictionModelParameters in the package ur_msgs.
typedef struct ur_msgs__srv__SetFrictionModelParameters_Response
{
  bool success;
} ur_msgs__srv__SetFrictionModelParameters_Response;

// Struct for a sequence of ur_msgs__srv__SetFrictionModelParameters_Response.
typedef struct ur_msgs__srv__SetFrictionModelParameters_Response__Sequence
{
  ur_msgs__srv__SetFrictionModelParameters_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} ur_msgs__srv__SetFrictionModelParameters_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // UR_MSGS__SRV__DETAIL__SET_FRICTION_MODEL_PARAMETERS__STRUCT_H_
