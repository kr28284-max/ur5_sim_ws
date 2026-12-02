// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__FUNCTIONS_H_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "ur_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "ur_msgs/msg/detail/tool_data_t2_msg__struct.h"

/// Initialize msg/ToolDataT2Msg message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * ur_msgs__msg__ToolDataT2Msg
 * )) before or use
 * ur_msgs__msg__ToolDataT2Msg__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__init(ur_msgs__msg__ToolDataT2Msg * msg);

/// Finalize msg/ToolDataT2Msg message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__ToolDataT2Msg__fini(ur_msgs__msg__ToolDataT2Msg * msg);

/// Create msg/ToolDataT2Msg message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * ur_msgs__msg__ToolDataT2Msg__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
ur_msgs__msg__ToolDataT2Msg *
ur_msgs__msg__ToolDataT2Msg__create();

/// Destroy msg/ToolDataT2Msg message.
/**
 * It calls
 * ur_msgs__msg__ToolDataT2Msg__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__ToolDataT2Msg__destroy(ur_msgs__msg__ToolDataT2Msg * msg);

/// Check for msg/ToolDataT2Msg message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__are_equal(const ur_msgs__msg__ToolDataT2Msg * lhs, const ur_msgs__msg__ToolDataT2Msg * rhs);

/// Copy a msg/ToolDataT2Msg message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__copy(
  const ur_msgs__msg__ToolDataT2Msg * input,
  ur_msgs__msg__ToolDataT2Msg * output);

/// Initialize array of msg/ToolDataT2Msg messages.
/**
 * It allocates the memory for the number of elements and calls
 * ur_msgs__msg__ToolDataT2Msg__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__Sequence__init(ur_msgs__msg__ToolDataT2Msg__Sequence * array, size_t size);

/// Finalize array of msg/ToolDataT2Msg messages.
/**
 * It calls
 * ur_msgs__msg__ToolDataT2Msg__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__ToolDataT2Msg__Sequence__fini(ur_msgs__msg__ToolDataT2Msg__Sequence * array);

/// Create array of msg/ToolDataT2Msg messages.
/**
 * It allocates the memory for the array and calls
 * ur_msgs__msg__ToolDataT2Msg__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
ur_msgs__msg__ToolDataT2Msg__Sequence *
ur_msgs__msg__ToolDataT2Msg__Sequence__create(size_t size);

/// Destroy array of msg/ToolDataT2Msg messages.
/**
 * It calls
 * ur_msgs__msg__ToolDataT2Msg__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__ToolDataT2Msg__Sequence__destroy(ur_msgs__msg__ToolDataT2Msg__Sequence * array);

/// Check for msg/ToolDataT2Msg message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__Sequence__are_equal(const ur_msgs__msg__ToolDataT2Msg__Sequence * lhs, const ur_msgs__msg__ToolDataT2Msg__Sequence * rhs);

/// Copy an array of msg/ToolDataT2Msg messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__ToolDataT2Msg__Sequence__copy(
  const ur_msgs__msg__ToolDataT2Msg__Sequence * input,
  ur_msgs__msg__ToolDataT2Msg__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__FUNCTIONS_H_
