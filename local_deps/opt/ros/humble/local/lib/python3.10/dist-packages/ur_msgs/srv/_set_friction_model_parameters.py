# generated from rosidl_generator_py/resource/_idl.py.em
# with input from ur_msgs:srv/SetFrictionModelParameters.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_SetFrictionModelParameters_Request(type):
    """Metaclass of message 'SetFrictionModelParameters_Request'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('ur_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ur_msgs.srv.SetFrictionModelParameters_Request')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__set_friction_model_parameters__request
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__set_friction_model_parameters__request
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__set_friction_model_parameters__request
            cls._TYPE_SUPPORT = module.type_support_msg__srv__set_friction_model_parameters__request
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__set_friction_model_parameters__request

            from ur_msgs.msg import FrictionModelParameters
            if FrictionModelParameters.__class__._TYPE_SUPPORT is None:
                FrictionModelParameters.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class SetFrictionModelParameters_Request(metaclass=Metaclass_SetFrictionModelParameters_Request):
    """Message class 'SetFrictionModelParameters_Request'."""

    __slots__ = [
        '_parameters',
    ]

    _fields_and_field_types = {
        'parameters': 'ur_msgs/FrictionModelParameters',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['ur_msgs', 'msg'], 'FrictionModelParameters'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from ur_msgs.msg import FrictionModelParameters
        self.parameters = kwargs.get('parameters', FrictionModelParameters())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.parameters != other.parameters:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def parameters(self):
        """Message field 'parameters'."""
        return self._parameters

    @parameters.setter
    def parameters(self, value):
        if __debug__:
            from ur_msgs.msg import FrictionModelParameters
            assert \
                isinstance(value, FrictionModelParameters), \
                "The 'parameters' field must be a sub message of type 'FrictionModelParameters'"
        self._parameters = value


# Import statements for member types

# already imported above
# import builtins

# already imported above
# import rosidl_parser.definition


class Metaclass_SetFrictionModelParameters_Response(type):
    """Metaclass of message 'SetFrictionModelParameters_Response'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('ur_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ur_msgs.srv.SetFrictionModelParameters_Response')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__srv__set_friction_model_parameters__response
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__srv__set_friction_model_parameters__response
            cls._CONVERT_TO_PY = module.convert_to_py_msg__srv__set_friction_model_parameters__response
            cls._TYPE_SUPPORT = module.type_support_msg__srv__set_friction_model_parameters__response
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__srv__set_friction_model_parameters__response

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class SetFrictionModelParameters_Response(metaclass=Metaclass_SetFrictionModelParameters_Response):
    """Message class 'SetFrictionModelParameters_Response'."""

    __slots__ = [
        '_success',
    ]

    _fields_and_field_types = {
        'success': 'boolean',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.success = kwargs.get('success', bool())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.success != other.success:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def success(self):
        """Message field 'success'."""
        return self._success

    @success.setter
    def success(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'success' field must be of type 'bool'"
        self._success = value


class Metaclass_SetFrictionModelParameters(type):
    """Metaclass of service 'SetFrictionModelParameters'."""

    _TYPE_SUPPORT = None

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('ur_msgs')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'ur_msgs.srv.SetFrictionModelParameters')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._TYPE_SUPPORT = module.type_support_srv__srv__set_friction_model_parameters

            from ur_msgs.srv import _set_friction_model_parameters
            if _set_friction_model_parameters.Metaclass_SetFrictionModelParameters_Request._TYPE_SUPPORT is None:
                _set_friction_model_parameters.Metaclass_SetFrictionModelParameters_Request.__import_type_support__()
            if _set_friction_model_parameters.Metaclass_SetFrictionModelParameters_Response._TYPE_SUPPORT is None:
                _set_friction_model_parameters.Metaclass_SetFrictionModelParameters_Response.__import_type_support__()


class SetFrictionModelParameters(metaclass=Metaclass_SetFrictionModelParameters):
    from ur_msgs.srv._set_friction_model_parameters import SetFrictionModelParameters_Request as Request
    from ur_msgs.srv._set_friction_model_parameters import SetFrictionModelParameters_Response as Response

    def __init__(self):
        raise NotImplementedError('Service classes can not be instantiated')
