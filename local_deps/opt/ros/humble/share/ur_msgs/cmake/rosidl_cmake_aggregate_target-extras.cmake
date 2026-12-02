# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target ur_msgs::ur_msgs
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${ur_msgs_TARGETS}.
if(ur_msgs_TARGETS AND NOT TARGET ur_msgs::ur_msgs)
  add_library(ur_msgs::ur_msgs INTERFACE IMPORTED)
  set_target_properties(ur_msgs::ur_msgs PROPERTIES
    INTERFACE_LINK_LIBRARIES "${ur_msgs_TARGETS}")
endif()
