// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from ur_msgs:msg/ToolDataT1Msg.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_HPP_
#define UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'configurable_digital_in_states'
// Member 'smart_panel_digital_in_states'
// Member 'digital_out_states'
#include "ur_msgs/msg/detail/digital__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__msg__ToolDataT1Msg __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__msg__ToolDataT1Msg __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ToolDataT1Msg_
{
  using Type = ToolDataT1Msg_<ContainerAllocator>;

  explicit ToolDataT1Msg_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->smart_panel_connected = false;
    }
  }

  explicit ToolDataT1Msg_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->smart_panel_connected = false;
    }
  }

  // field types and members
  using _configurable_digital_in_states_type =
    std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>>;
  _configurable_digital_in_states_type configurable_digital_in_states;
  using _smart_panel_digital_in_states_type =
    std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>>;
  _smart_panel_digital_in_states_type smart_panel_digital_in_states;
  using _digital_out_states_type =
    std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>>;
  _digital_out_states_type digital_out_states;
  using _smart_panel_connected_type =
    bool;
  _smart_panel_connected_type smart_panel_connected;

  // setters for named parameter idiom
  Type & set__configurable_digital_in_states(
    const std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>> & _arg)
  {
    this->configurable_digital_in_states = _arg;
    return *this;
  }
  Type & set__smart_panel_digital_in_states(
    const std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>> & _arg)
  {
    this->smart_panel_digital_in_states = _arg;
    return *this;
  }
  Type & set__digital_out_states(
    const std::vector<ur_msgs::msg::Digital_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<ur_msgs::msg::Digital_<ContainerAllocator>>> & _arg)
  {
    this->digital_out_states = _arg;
    return *this;
  }
  Type & set__smart_panel_connected(
    const bool & _arg)
  {
    this->smart_panel_connected = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__msg__ToolDataT1Msg
    std::shared_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__msg__ToolDataT1Msg
    std::shared_ptr<ur_msgs::msg::ToolDataT1Msg_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ToolDataT1Msg_ & other) const
  {
    if (this->configurable_digital_in_states != other.configurable_digital_in_states) {
      return false;
    }
    if (this->smart_panel_digital_in_states != other.smart_panel_digital_in_states) {
      return false;
    }
    if (this->digital_out_states != other.digital_out_states) {
      return false;
    }
    if (this->smart_panel_connected != other.smart_panel_connected) {
      return false;
    }
    return true;
  }
  bool operator!=(const ToolDataT1Msg_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ToolDataT1Msg_

// alias to use template instance with default allocator
using ToolDataT1Msg =
  ur_msgs::msg::ToolDataT1Msg_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace ur_msgs

#endif  // UR_MSGS__MSG__DETAIL__TOOL_DATA_T1_MSG__STRUCT_HPP_
