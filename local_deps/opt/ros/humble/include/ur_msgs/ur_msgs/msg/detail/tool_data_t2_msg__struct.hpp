// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from ur_msgs:msg/ToolDataT2Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__ur_msgs__msg__ToolDataT2Msg __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__msg__ToolDataT2Msg __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ToolDataT2Msg_
{
  using Type = ToolDataT2Msg_<ContainerAllocator>;

  explicit ToolDataT2Msg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->tool_output_voltage = 0.0f;
      this->tool_current = 0.0f;
    }
  }

  explicit ToolDataT2Msg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->tool_output_voltage = 0.0f;
      this->tool_current = 0.0f;
    }
  }

  // field types and members
  using _tool_output_voltage_type =
    float;
  _tool_output_voltage_type tool_output_voltage;
  using _tool_current_type =
    float;
  _tool_current_type tool_current;

  // setters for named parameter idiom
  Type & set__tool_output_voltage(
    const float & _arg)
  {
    this->tool_output_voltage = _arg;
    return *this;
  }
  Type & set__tool_current(
    const float & _arg)
  {
    this->tool_current = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__msg__ToolDataT2Msg
    std::shared_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__msg__ToolDataT2Msg
    std::shared_ptr<ur_msgs::msg::ToolDataT2Msg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ToolDataT2Msg_ & other) const
  {
    if (this->tool_output_voltage != other.tool_output_voltage) {
      return false;
    }
    if (this->tool_current != other.tool_current) {
      return false;
    }
    return true;
  }
  bool operator!=(const ToolDataT2Msg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ToolDataT2Msg_

// alias to use template instance with default allocator
using ToolDataT2Msg =
  ur_msgs::msg::ToolDataT2Msg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace ur_msgs

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T2_MSG__STRUCT_HPP_
