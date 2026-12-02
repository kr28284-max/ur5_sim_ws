// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice
#include "ur_msgs/msg/detail/tool_data_t2_msg__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
ur_msgs__msg__ToolDataT2Msg__init(ur_msgs__msg__ToolDataT2Msg * msg)
{
  if (!msg) {
    return false;
  }
  // tool_output_voltage
  // tool_current
  return true;
}

void
ur_msgs__msg__ToolDataT2Msg__fini(ur_msgs__msg__ToolDataT2Msg * msg)
{
  if (!msg) {
    return;
  }
  // tool_output_voltage
  // tool_current
}

bool
ur_msgs__msg__ToolDataT2Msg__are_equal(const ur_msgs__msg__ToolDataT2Msg * lhs, const ur_msgs__msg__ToolDataT2Msg * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // tool_output_voltage
  if (lhs->tool_output_voltage != rhs->tool_output_voltage) {
    return false;
  }
  // tool_current
  if (lhs->tool_current != rhs->tool_current) {
    return false;
  }
  return true;
}

bool
ur_msgs__msg__ToolDataT2Msg__copy(
  const ur_msgs__msg__ToolDataT2Msg * input,
  ur_msgs__msg__ToolDataT2Msg * output)
{
  if (!input || !output) {
    return false;
  }
  // tool_output_voltage
  output->tool_output_voltage = input->tool_output_voltage;
  // tool_current
  output->tool_current = input->tool_current;
  return true;
}

ur_msgs__msg__ToolDataT2Msg *
ur_msgs__msg__ToolDataT2Msg__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__msg__ToolDataT2Msg * msg = (ur_msgs__msg__ToolDataT2Msg *)allocator.allocate(sizeof(ur_msgs__msg__ToolDataT2Msg), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(ur_msgs__msg__ToolDataT2Msg));
  bool success = ur_msgs__msg__ToolDataT2Msg__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
ur_msgs__msg__ToolDataT2Msg__destroy(ur_msgs__msg__ToolDataT2Msg * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    ur_msgs__msg__ToolDataT2Msg__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
ur_msgs__msg__ToolDataT2Msg__Sequence__init(ur_msgs__msg__ToolDataT2Msg__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__msg__ToolDataT2Msg * data = NULL;

  if (size) {
    data = (ur_msgs__msg__ToolDataT2Msg *)allocator.zero_allocate(size, sizeof(ur_msgs__msg__ToolDataT2Msg), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = ur_msgs__msg__ToolDataT2Msg__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        ur_msgs__msg__ToolDataT2Msg__fini(&data[i - 1]);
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
ur_msgs__msg__ToolDataT2Msg__Sequence__fini(ur_msgs__msg__ToolDataT2Msg__Sequence * array)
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
      ur_msgs__msg__ToolDataT2Msg__fini(&array->data[i]);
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

ur_msgs__msg__ToolDataT2Msg__Sequence *
ur_msgs__msg__ToolDataT2Msg__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  ur_msgs__msg__ToolDataT2Msg__Sequence * array = (ur_msgs__msg__ToolDataT2Msg__Sequence *)allocator.allocate(sizeof(ur_msgs__msg__ToolDataT2Msg__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = ur_msgs__msg__ToolDataT2Msg__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
ur_msgs__msg__ToolDataT2Msg__Sequence__destroy(ur_msgs__msg__ToolDataT2Msg__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    ur_msgs__msg__ToolDataT2Msg__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
ur_msgs__msg__ToolDataT2Msg__Sequence__are_equal(const ur_msgs__msg__ToolDataT2Msg__Sequence * lhs, const ur_msgs__msg__ToolDataT2Msg__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!ur_msgs__msg__ToolDataT2Msg__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
ur_msgs__msg__ToolDataT2Msg__Sequence__copy(
  const ur_msgs__msg__ToolDataT2Msg__Sequence * input,
  ur_msgs__msg__ToolDataT2Msg__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(ur_msgs__msg__ToolDataT2Msg);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    ur_msgs__msg__ToolDataT2Msg * data =
      (ur_msgs__msg__ToolDataT2Msg *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!ur_msgs__msg__ToolDataT2Msg__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          ur_msgs__msg__ToolDataT2Msg__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!ur_msgs__msg__ToolDataT2Msg__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
