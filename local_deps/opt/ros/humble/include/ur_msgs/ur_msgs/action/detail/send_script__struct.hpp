// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from ur_msgs:action/SendScript.idl
// generated code does not contain a copyright notice

#ifndef UR_MSGS__ACTION__DETAIL__SEND_SCRIPT__STRUCT_HPP_
#define UR_MSGS__ACTION__DETAIL__SEND_SCRIPT__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'start_timeout'
#include "builtin_interfaces/msg/detail/duration__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_Goal __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_Goal __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_Goal_
{
  using Type = SendScript_Goal_<ContainerAllocator>;

  explicit SendScript_Goal_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : start_timeout(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::DEFAULTS_ONLY == _init)
    {
      this->script_name = "";
      this->fail_on_warnings = true;
    } else if (rosidl_runtime_cpp::MessageInitialization::ZERO == _init) {
      this->program = "";
      this->script_name = "";
      this->fail_on_warnings = false;
    }
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->program = "";
    }
  }

  explicit SendScript_Goal_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : program(_alloc),
    script_name(_alloc),
    start_timeout(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::DEFAULTS_ONLY == _init)
    {
      this->script_name = "";
      this->fail_on_warnings = true;
    } else if (rosidl_runtime_cpp::MessageInitialization::ZERO == _init) {
      this->program = "";
      this->script_name = "";
      this->fail_on_warnings = false;
    }
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->program = "";
    }
  }

  // field types and members
  using _program_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _program_type program;
  using _script_name_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _script_name_type script_name;
  using _start_timeout_type =
    builtin_interfaces::msg::Duration_<ContainerAllocator>;
  _start_timeout_type start_timeout;
  using _fail_on_warnings_type =
    bool;
  _fail_on_warnings_type fail_on_warnings;

  // setters for named parameter idiom
  Type & set__program(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->program = _arg;
    return *this;
  }
  Type & set__script_name(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->script_name = _arg;
    return *this;
  }
  Type & set__start_timeout(
    const builtin_interfaces::msg::Duration_<ContainerAllocator> & _arg)
  {
    this->start_timeout = _arg;
    return *this;
  }
  Type & set__fail_on_warnings(
    const bool & _arg)
  {
    this->fail_on_warnings = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_Goal_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_Goal_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Goal_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Goal_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_Goal
    std::shared_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_Goal
    std::shared_ptr<ur_msgs::action::SendScript_Goal_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_Goal_ & other) const
  {
    if (this->program != other.program) {
      return false;
    }
    if (this->script_name != other.script_name) {
      return false;
    }
    if (this->start_timeout != other.start_timeout) {
      return false;
    }
    if (this->fail_on_warnings != other.fail_on_warnings) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_Goal_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_Goal_

// alias to use template instance with default allocator
using SendScript_Goal =
  ur_msgs::action::SendScript_Goal_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs


#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_Result __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_Result __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_Result_
{
  using Type = SendScript_Result_<ContainerAllocator>;

  explicit SendScript_Result_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit SendScript_Result_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _message_type message;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->message = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_Result_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_Result_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Result_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Result_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_Result
    std::shared_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_Result
    std::shared_ptr<ur_msgs::action::SendScript_Result_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_Result_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_Result_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_Result_

// alias to use template instance with default allocator
using SendScript_Result =
  ur_msgs::action::SendScript_Result_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs


#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_Feedback __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_Feedback __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_Feedback_
{
  using Type = SendScript_Feedback_<ContainerAllocator>;

  explicit SendScript_Feedback_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  explicit SendScript_Feedback_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->structure_needs_at_least_one_member = 0;
    }
  }

  // field types and members
  using _structure_needs_at_least_one_member_type =
    uint8_t;
  _structure_needs_at_least_one_member_type structure_needs_at_least_one_member;


  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_Feedback_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_Feedback_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Feedback_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_Feedback_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_Feedback
    std::shared_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_Feedback
    std::shared_ptr<ur_msgs::action::SendScript_Feedback_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_Feedback_ & other) const
  {
    if (this->structure_needs_at_least_one_member != other.structure_needs_at_least_one_member) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_Feedback_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_Feedback_

// alias to use template instance with default allocator
using SendScript_Feedback =
  ur_msgs::action::SendScript_Feedback_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs


// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'goal'
#include "ur_msgs/action/detail/send_script__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_SendGoal_Request __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_SendGoal_Request __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_SendGoal_Request_
{
  using Type = SendScript_SendGoal_Request_<ContainerAllocator>;

  explicit SendScript_SendGoal_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    goal(_init)
  {
    (void)_init;
  }

  explicit SendScript_SendGoal_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init),
    goal(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;
  using _goal_type =
    ur_msgs::action::SendScript_Goal_<ContainerAllocator>;
  _goal_type goal;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__goal(
    const ur_msgs::action::SendScript_Goal_<ContainerAllocator> & _arg)
  {
    this->goal = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_SendGoal_Request
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_SendGoal_Request
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_SendGoal_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->goal != other.goal) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_SendGoal_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_SendGoal_Request_

// alias to use template instance with default allocator
using SendScript_SendGoal_Request =
  ur_msgs::action::SendScript_SendGoal_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_SendGoal_Response __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_SendGoal_Response __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_SendGoal_Response_
{
  using Type = SendScript_SendGoal_Response_<ContainerAllocator>;

  explicit SendScript_SendGoal_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->accepted = false;
    }
  }

  explicit SendScript_SendGoal_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->accepted = false;
    }
  }

  // field types and members
  using _accepted_type =
    bool;
  _accepted_type accepted;
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;

  // setters for named parameter idiom
  Type & set__accepted(
    const bool & _arg)
  {
    this->accepted = _arg;
    return *this;
  }
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_SendGoal_Response
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_SendGoal_Response
    std::shared_ptr<ur_msgs::action::SendScript_SendGoal_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_SendGoal_Response_ & other) const
  {
    if (this->accepted != other.accepted) {
      return false;
    }
    if (this->stamp != other.stamp) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_SendGoal_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_SendGoal_Response_

// alias to use template instance with default allocator
using SendScript_SendGoal_Response =
  ur_msgs::action::SendScript_SendGoal_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs

namespace ur_msgs
{

namespace action
{

struct SendScript_SendGoal
{
  using Request = ur_msgs::action::SendScript_SendGoal_Request;
  using Response = ur_msgs::action::SendScript_SendGoal_Response;
};

}  // namespace action

}  // namespace ur_msgs


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_GetResult_Request __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_GetResult_Request __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_GetResult_Request_
{
  using Type = SendScript_GetResult_Request_<ContainerAllocator>;

  explicit SendScript_GetResult_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init)
  {
    (void)_init;
  }

  explicit SendScript_GetResult_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_GetResult_Request
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_GetResult_Request
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_GetResult_Request_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_GetResult_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_GetResult_Request_

// alias to use template instance with default allocator
using SendScript_GetResult_Request =
  ur_msgs::action::SendScript_GetResult_Request_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs


// Include directives for member types
// Member 'result'
// already included above
// #include "ur_msgs/action/detail/send_script__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_GetResult_Response __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_GetResult_Response __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_GetResult_Response_
{
  using Type = SendScript_GetResult_Response_<ContainerAllocator>;

  explicit SendScript_GetResult_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : result(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->status = 0;
    }
  }

  explicit SendScript_GetResult_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : result(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->status = 0;
    }
  }

  // field types and members
  using _status_type =
    int8_t;
  _status_type status;
  using _result_type =
    ur_msgs::action::SendScript_Result_<ContainerAllocator>;
  _result_type result;

  // setters for named parameter idiom
  Type & set__status(
    const int8_t & _arg)
  {
    this->status = _arg;
    return *this;
  }
  Type & set__result(
    const ur_msgs::action::SendScript_Result_<ContainerAllocator> & _arg)
  {
    this->result = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_GetResult_Response
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_GetResult_Response
    std::shared_ptr<ur_msgs::action::SendScript_GetResult_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_GetResult_Response_ & other) const
  {
    if (this->status != other.status) {
      return false;
    }
    if (this->result != other.result) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_GetResult_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_GetResult_Response_

// alias to use template instance with default allocator
using SendScript_GetResult_Response =
  ur_msgs::action::SendScript_GetResult_Response_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs

namespace ur_msgs
{

namespace action
{

struct SendScript_GetResult
{
  using Request = ur_msgs::action::SendScript_GetResult_Request;
  using Response = ur_msgs::action::SendScript_GetResult_Response;
};

}  // namespace action

}  // namespace ur_msgs


// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.hpp"
// Member 'feedback'
// already included above
// #include "ur_msgs/action/detail/send_script__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__ur_msgs__action__SendScript_FeedbackMessage __attribute__((deprecated))
#else
# define DEPRECATED__ur_msgs__action__SendScript_FeedbackMessage __declspec(deprecated)
#endif

namespace ur_msgs
{

namespace action
{

// message struct
template<class ContainerAllocator>
struct SendScript_FeedbackMessage_
{
  using Type = SendScript_FeedbackMessage_<ContainerAllocator>;

  explicit SendScript_FeedbackMessage_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_init),
    feedback(_init)
  {
    (void)_init;
  }

  explicit SendScript_FeedbackMessage_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : goal_id(_alloc, _init),
    feedback(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _goal_id_type =
    unique_identifier_msgs::msg::UUID_<ContainerAllocator>;
  _goal_id_type goal_id;
  using _feedback_type =
    ur_msgs::action::SendScript_Feedback_<ContainerAllocator>;
  _feedback_type feedback;

  // setters for named parameter idiom
  Type & set__goal_id(
    const unique_identifier_msgs::msg::UUID_<ContainerAllocator> & _arg)
  {
    this->goal_id = _arg;
    return *this;
  }
  Type & set__feedback(
    const ur_msgs::action::SendScript_Feedback_<ContainerAllocator> & _arg)
  {
    this->feedback = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> *;
  using ConstRawPtr =
    const ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__ur_msgs__action__SendScript_FeedbackMessage
    std::shared_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__ur_msgs__action__SendScript_FeedbackMessage
    std::shared_ptr<ur_msgs::action::SendScript_FeedbackMessage_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SendScript_FeedbackMessage_ & other) const
  {
    if (this->goal_id != other.goal_id) {
      return false;
    }
    if (this->feedback != other.feedback) {
      return false;
    }
    return true;
  }
  bool operator!=(const SendScript_FeedbackMessage_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SendScript_FeedbackMessage_

// alias to use template instance with default allocator
using SendScript_FeedbackMessage =
  ur_msgs::action::SendScript_FeedbackMessage_<std::allocator<void>>;

// constant definitions

}  // namespace action

}  // namespace ur_msgs

#include "action_msgs/srv/cancel_goal.hpp"
#include "action_msgs/msg/goal_info.hpp"
#include "action_msgs/msg/goal_status_array.hpp"

namespace ur_msgs
{

namespace action
{

struct SendScript
{
  /// The goal message defined in the action definition.
  using Goal = ur_msgs::action::SendScript_Goal;
  /// The result message defined in the action definition.
  using Result = ur_msgs::action::SendScript_Result;
  /// The feedback message defined in the action definition.
  using Feedback = ur_msgs::action::SendScript_Feedback;

  struct Impl
  {
    /// The send_goal service using a wrapped version of the goal message as a request.
    using SendGoalService = ur_msgs::action::SendScript_SendGoal;
    /// The get_result service using a wrapped version of the result message as a response.
    using GetResultService = ur_msgs::action::SendScript_GetResult;
    /// The feedback message with generic fields which wraps the feedback message.
    using FeedbackMessage = ur_msgs::action::SendScript_FeedbackMessage;

    /// The generic service to cancel a goal.
    using CancelGoalService = action_msgs::srv::CancelGoal;
    /// The generic message for the status of a goal.
    using GoalStatusMessage = action_msgs::msg::GoalStatusArray;
  };
};

typedef struct SendScript SendScript;

}  // namespace action

}  // namespace ur_msgs

#endif  // UR_MSGS__ACTION__DETAIL__SEND_SCRIPT__STRUCT_HPP_
