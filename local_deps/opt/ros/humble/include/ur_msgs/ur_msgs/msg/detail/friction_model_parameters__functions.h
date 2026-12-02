// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from ur_msgs:msg/FrictionModelParameters.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__FRICTION_MODEL_PARAMETERS__FUNCTIONS_H_
#define UR_MSGS__MSG__DETAIL__FRICTION_MODEL_PARAMETERS__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "ur_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "ur_msgs/msg/detail/friction_model_parameters__struct.h"

/// Initialize msg/FrictionModelParameters message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * ur_msgs__msg__FrictionModelParameters
 * )) before or use
 * ur_msgs__msg__FrictionModelParameters__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__FrictionModelParameters__init(ur_msgs__msg__FrictionModelParameters * msg);

/// Finalize msg/FrictionModelParameters message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__FrictionModelParameters__fini(ur_msgs__msg__FrictionModelParameters * msg);

/// Create msg/FrictionModelParameters message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * ur_msgs__msg__FrictionModelParameters__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
ur_msgs__msg__FrictionModelParameters *
ur_msgs__msg__FrictionModelParameters__create();

/// Destroy msg/FrictionModelParameters message.
/**
 * It calls
 * ur_msgs__msg__FrictionModelParameters__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__FrictionModelParameters__destroy(ur_msgs__msg__FrictionModelParameters * msg);

/// Check for msg/FrictionModelParameters message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__FrictionModelParameters__are_equal(const ur_msgs__msg__FrictionModelParameters * lhs, const ur_msgs__msg__FrictionModelParameters * rhs);

/// Copy a msg/FrictionModelParameters message.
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
ur_msgs__msg__FrictionModelParameters__copy(
  const ur_msgs__msg__FrictionModelParameters * input,
  ur_msgs__msg__FrictionModelParameters * output);

/// Initialize array of msg/FrictionModelParameters messages.
/**
 * It allocates the memory for the number of elements and calls
 * ur_msgs__msg__FrictionModelParameters__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__FrictionModelParameters__Sequence__init(ur_msgs__msg__FrictionModelParameters__Sequence * array, size_t size);

/// Finalize array of msg/FrictionModelParameters messages.
/**
 * It calls
 * ur_msgs__msg__FrictionModelParameters__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__FrictionModelParameters__Sequence__fini(ur_msgs__msg__FrictionModelParameters__Sequence * array);

/// Create array of msg/FrictionModelParameters messages.
/**
 * It allocates the memory for the array and calls
 * ur_msgs__msg__FrictionModelParameters__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
ur_msgs__msg__FrictionModelParameters__Sequence *
ur_msgs__msg__FrictionModelParameters__Sequence__create(size_t size);

/// Destroy array of msg/FrictionModelParameters messages.
/**
 * It calls
 * ur_msgs__msg__FrictionModelParameters__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
void
ur_msgs__msg__FrictionModelParameters__Sequence__destroy(ur_msgs__msg__FrictionModelParameters__Sequence * array);

/// Check for msg/FrictionModelParameters message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_ur_msgs
bool
ur_msgs__msg__FrictionModelParameters__Sequence__are_equal(const ur_msgs__msg__FrictionModelParameters__Sequence * lhs, const ur_msgs__msg__FrictionModelParameters__Sequence * rhs);

/// Copy an array of msg/FrictionModelParameters messages.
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
ur_msgs__msg__FrictionModelParameters__Sequence__copy(
  const ur_msgs__msg__FrictionModelParameters__Sequence * input,
  ur_msgs__msg__FrictionModelParameters__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // UR_MSGS__MSG__DETAIL__FRICTION_MODEL_PARAMETERS__FUNCTIONS_H_
