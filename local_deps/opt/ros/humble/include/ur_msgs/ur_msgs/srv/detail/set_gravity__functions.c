// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from ur_msgs:srv/SetGravity.idl
// generated code does not contain a copyright notice
#include "ur_msgs/srv/detail/set_gravity__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

// Include directives for member types
// Member `gravity`
#include "geometry_msgs/msg/detail/vector3_stamped__functions.h"

bool
ur_msgs__srv__SetGravity_Request__init(ur_msgs__srv__SetGravity_Request * msg)
{
  if (!msg) {
    return false;
  }
  // gravity
  if (!geometry_msgs__msg__Vector3Stamped__init(&msg->gravity)) {
    ur_msgs__srv__SetGravity_Request__fini(msg);
    return false;
  }
  return true;
}

void
ur_msgs__srv__SetGravity_Request__fini(ur_msgs__srv__SetGravity_Request * msg)
{
  if (!msg) {
    return;
  }
  // gravity
  geometry_msgs__msg__Vector3Stamped__fini(&msg->gravity);
}

bool
ur_msgs__srv__SetGravity_Request__are_equal(const ur_msgs__srv__SetGravity_Request * lhs, const ur_msgs__srv__SetGravity_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // gravity
  if (!geometry_msgs__msg__Vector3Stamped__are_equal(
      &(lhs->gravity), &(rhs->gravity)))
  {
    return false;
  }
  return true;
}

bool
ur_msgs__srv__SetGravity_Request__copy(
  const ur_msgs__srv__SetGravity_Request * input,
  ur_msgs__srv__SetGravity_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // gravity
  if (!geometry_msgs__msg__Vector3Stamped__copy(
      &(input->gravity), &(output->gravity)))
  {
    return false;
  }
  return true;
}

ur_msgs__srv__SetGravity_Request *
ur_msgs__srv__SetGravity_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Request * msg = (ur_msgs__srv__SetGravity_Request *)allocator.allocate(sizeof(ur_msgs__srv__SetGravity_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(ur_msgs__srv__SetGravity_Request));
  bool success = ur_msgs__srv__SetGravity_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
ur_msgs__srv__SetGravity_Request__destroy(ur_msgs__srv__SetGravity_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    ur_msgs__srv__SetGravity_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
ur_msgs__srv__SetGravity_Request__Sequence__init(ur_msgs__srv__SetGravity_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Request * data = NULL;

  if (size) {
    data = (ur_msgs__srv__SetGravity_Request *)allocator.zero_allocate(size, sizeof(ur_msgs__srv__SetGravity_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = ur_msgs__srv__SetGravity_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        ur_msgs__srv__SetGravity_Request__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
ur_msgs__srv__SetGravity_Request__Sequence__fini(ur_msgs__srv__SetGravity_Request__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      ur_msgs__srv__SetGravity_Request__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

ur_msgs__srv__SetGravity_Request__Sequence *
ur_msgs__srv__SetGravity_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Request__Sequence * array = (ur_msgs__srv__SetGravity_Request__Sequence *)allocator.allocate(sizeof(ur_msgs__srv__SetGravity_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = ur_msgs__srv__SetGravity_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
ur_msgs__srv__SetGravity_Request__Sequence__destroy(ur_msgs__srv__SetGravity_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    ur_msgs__srv__SetGravity_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
ur_msgs__srv__SetGravity_Request__Sequence__are_equal(const ur_msgs__srv__SetGravity_Request__Sequence * lhs, const ur_msgs__srv__SetGravity_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!ur_msgs__srv__SetGravity_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
ur_msgs__srv__SetGravity_Request__Sequence__copy(
  const ur_msgs__srv__SetGravity_Request__Sequence * input,
  ur_msgs__srv__SetGravity_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(ur_msgs__srv__SetGravity_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    ur_msgs__srv__SetGravity_Request * data =
      (ur_msgs__srv__SetGravity_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!ur_msgs__srv__SetGravity_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          ur_msgs__srv__SetGravity_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!ur_msgs__srv__SetGravity_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `status`
#include "rosidl_runtime_c/string_functions.h"

bool
ur_msgs__srv__SetGravity_Response__init(ur_msgs__srv__SetGravity_Response * msg)
{
  if (!msg) {
    return false;
  }
  // success
  // status
  if (!rosidl_runtime_c__String__init(&msg->status)) {
    ur_msgs__srv__SetGravity_Response__fini(msg);
    return false;
  }
  return true;
}

void
ur_msgs__srv__SetGravity_Response__fini(ur_msgs__srv__SetGravity_Response * msg)
{
  if (!msg) {
    return;
  }
  // success
  // status
  rosidl_runtime_c__String__fini(&msg->status);
}

bool
ur_msgs__srv__SetGravity_Response__are_equal(const ur_msgs__srv__SetGravity_Response * lhs, const ur_msgs__srv__SetGravity_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // success
  if (lhs->success != rhs->success) {
    return false;
  }
  // status
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->status), &(rhs->status)))
  {
    return false;
  }
  return true;
}

bool
ur_msgs__srv__SetGravity_Response__copy(
  const ur_msgs__srv__SetGravity_Response * input,
  ur_msgs__srv__SetGravity_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // success
  output->success = input->success;
  // status
  if (!rosidl_runtime_c__String__copy(
      &(input->status), &(output->status)))
  {
    return false;
  }
  return true;
}

ur_msgs__srv__SetGravity_Response *
ur_msgs__srv__SetGravity_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Response * msg = (ur_msgs__srv__SetGravity_Response *)allocator.allocate(sizeof(ur_msgs__srv__SetGravity_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(ur_msgs__srv__SetGravity_Response));
  bool success = ur_msgs__srv__SetGravity_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
ur_msgs__srv__SetGravity_Response__destroy(ur_msgs__srv__SetGravity_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    ur_msgs__srv__SetGravity_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
ur_msgs__srv__SetGravity_Response__Sequence__init(ur_msgs__srv__SetGravity_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Response * data = NULL;

  if (size) {
    data = (ur_msgs__srv__SetGravity_Response *)allocator.zero_allocate(size, sizeof(ur_msgs__srv__SetGravity_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = ur_msgs__srv__SetGravity_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        ur_msgs__srv__SetGravity_Response__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
ur_msgs__srv__SetGravity_Response__Sequence__fini(ur_msgs__srv__SetGravity_Response__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      ur_msgs__srv__SetGravity_Response__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

ur_msgs__srv__SetGravity_Response__Sequence *
ur_msgs__srv__SetGravity_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__srv__SetGravity_Response__Sequence * array = (ur_msgs__srv__SetGravity_Response__Sequence *)allocator.allocate(sizeof(ur_msgs__srv__SetGravity_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = ur_msgs__srv__SetGravity_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
ur_msgs__srv__SetGravity_Response__Sequence__destroy(ur_msgs__srv__SetGravity_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    ur_msgs__srv__SetGravity_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
ur_msgs__srv__SetGravity_Response__Sequence__are_equal(const ur_msgs__srv__SetGravity_Response__Sequence * lhs, const ur_msgs__srv__SetGravity_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!ur_msgs__srv__SetGravity_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
ur_msgs__srv__SetGravity_Response__Sequence__copy(
  const ur_msgs__srv__SetGravity_Response__Sequence * input,
  ur_msgs__srv__SetGravity_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(ur_msgs__srv__SetGravity_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    ur_msgs__srv__SetGravity_Response * data =
      (ur_msgs__srv__SetGravity_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!ur_msgs__srv__SetGravity_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          ur_msgs__srv__SetGravity_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!ur_msgs__srv__SetGravity_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
