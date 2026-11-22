# generated from rosidl_generator_py/resource/_idl.py.em
# with input from rov_comm:msg/BaseCommand.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'thruster'
# Member 'gripper'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_BaseCommand(type):
    """Metaclass of message 'BaseCommand'."""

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
            module = import_type_support('rov_comm')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'rov_comm.msg.BaseCommand')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__base_command
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__base_command
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__base_command
            cls._TYPE_SUPPORT = module.type_support_msg__msg__base_command
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__base_command

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class BaseCommand(metaclass=Metaclass_BaseCommand):
    """Message class 'BaseCommand'."""

    __slots__ = [
        '_header',
        '_target_pixhawk',
        '_e_stop',
        '_cmd_forward',
        '_cmd_lateral',
        '_cmd_throttle',
        '_thruster',
        '_cmd_yaw',
        '_cmd_pitch',
        '_cmd_roll',
        '_mode',
        '_state',
        '_arming',
        '_mission_state',
        '_left_x',
        '_left_y',
        '_right_x',
        '_right_y',
        '_l2',
        '_r2',
        '_dpad_x',
        '_dpad_y',
        '_cross',
        '_circle',
        '_triangle',
        '_square',
        '_l1',
        '_r1',
        '_l2_btn',
        '_r2_btn',
        '_select',
        '_start',
        '_l3',
        '_r3',
        '_home',
        '_controller_handler',
        '_gripper',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'target_pixhawk': 'int8',
        'e_stop': 'boolean',
        'cmd_forward': 'float',
        'cmd_lateral': 'float',
        'cmd_throttle': 'float',
        'thruster': 'float[6]',
        'cmd_yaw': 'float',
        'cmd_pitch': 'float',
        'cmd_roll': 'float',
        'mode': 'int32',
        'state': 'int32',
        'arming': 'int32',
        'mission_state': 'int32',
        'left_x': 'float',
        'left_y': 'float',
        'right_x': 'float',
        'right_y': 'float',
        'l2': 'float',
        'r2': 'float',
        'dpad_x': 'float',
        'dpad_y': 'float',
        'cross': 'boolean',
        'circle': 'boolean',
        'triangle': 'boolean',
        'square': 'boolean',
        'l1': 'boolean',
        'r1': 'boolean',
        'l2_btn': 'boolean',
        'r2_btn': 'boolean',
        'select': 'boolean',
        'start': 'boolean',
        'l3': 'boolean',
        'r3': 'boolean',
        'home': 'boolean',
        'controller_handler': 'int8',
        'gripper': 'float[2]',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('float'), 6),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('int8'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('float'), 2),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.target_pixhawk = kwargs.get('target_pixhawk', int())
        self.e_stop = kwargs.get('e_stop', bool())
        self.cmd_forward = kwargs.get('cmd_forward', float())
        self.cmd_lateral = kwargs.get('cmd_lateral', float())
        self.cmd_throttle = kwargs.get('cmd_throttle', float())
        if 'thruster' not in kwargs:
            self.thruster = numpy.zeros(6, dtype=numpy.float32)
        else:
            self.thruster = kwargs.get('thruster')
        self.cmd_yaw = kwargs.get('cmd_yaw', float())
        self.cmd_pitch = kwargs.get('cmd_pitch', float())
        self.cmd_roll = kwargs.get('cmd_roll', float())
        self.mode = kwargs.get('mode', int())
        self.state = kwargs.get('state', int())
        self.arming = kwargs.get('arming', int())
        self.mission_state = kwargs.get('mission_state', int())
        self.left_x = kwargs.get('left_x', float())
        self.left_y = kwargs.get('left_y', float())
        self.right_x = kwargs.get('right_x', float())
        self.right_y = kwargs.get('right_y', float())
        self.l2 = kwargs.get('l2', float())
        self.r2 = kwargs.get('r2', float())
        self.dpad_x = kwargs.get('dpad_x', float())
        self.dpad_y = kwargs.get('dpad_y', float())
        self.cross = kwargs.get('cross', bool())
        self.circle = kwargs.get('circle', bool())
        self.triangle = kwargs.get('triangle', bool())
        self.square = kwargs.get('square', bool())
        self.l1 = kwargs.get('l1', bool())
        self.r1 = kwargs.get('r1', bool())
        self.l2_btn = kwargs.get('l2_btn', bool())
        self.r2_btn = kwargs.get('r2_btn', bool())
        self.select = kwargs.get('select', bool())
        self.start = kwargs.get('start', bool())
        self.l3 = kwargs.get('l3', bool())
        self.r3 = kwargs.get('r3', bool())
        self.home = kwargs.get('home', bool())
        self.controller_handler = kwargs.get('controller_handler', int())
        if 'gripper' not in kwargs:
            self.gripper = numpy.zeros(2, dtype=numpy.float32)
        else:
            self.gripper = kwargs.get('gripper')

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
        if self.header != other.header:
            return False
        if self.target_pixhawk != other.target_pixhawk:
            return False
        if self.e_stop != other.e_stop:
            return False
        if self.cmd_forward != other.cmd_forward:
            return False
        if self.cmd_lateral != other.cmd_lateral:
            return False
        if self.cmd_throttle != other.cmd_throttle:
            return False
        if any(self.thruster != other.thruster):
            return False
        if self.cmd_yaw != other.cmd_yaw:
            return False
        if self.cmd_pitch != other.cmd_pitch:
            return False
        if self.cmd_roll != other.cmd_roll:
            return False
        if self.mode != other.mode:
            return False
        if self.state != other.state:
            return False
        if self.arming != other.arming:
            return False
        if self.mission_state != other.mission_state:
            return False
        if self.left_x != other.left_x:
            return False
        if self.left_y != other.left_y:
            return False
        if self.right_x != other.right_x:
            return False
        if self.right_y != other.right_y:
            return False
        if self.l2 != other.l2:
            return False
        if self.r2 != other.r2:
            return False
        if self.dpad_x != other.dpad_x:
            return False
        if self.dpad_y != other.dpad_y:
            return False
        if self.cross != other.cross:
            return False
        if self.circle != other.circle:
            return False
        if self.triangle != other.triangle:
            return False
        if self.square != other.square:
            return False
        if self.l1 != other.l1:
            return False
        if self.r1 != other.r1:
            return False
        if self.l2_btn != other.l2_btn:
            return False
        if self.r2_btn != other.r2_btn:
            return False
        if self.select != other.select:
            return False
        if self.start != other.start:
            return False
        if self.l3 != other.l3:
            return False
        if self.r3 != other.r3:
            return False
        if self.home != other.home:
            return False
        if self.controller_handler != other.controller_handler:
            return False
        if any(self.gripper != other.gripper):
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def target_pixhawk(self):
        """Message field 'target_pixhawk'."""
        return self._target_pixhawk

    @target_pixhawk.setter
    def target_pixhawk(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'target_pixhawk' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'target_pixhawk' field must be an integer in [-128, 127]"
        self._target_pixhawk = value

    @builtins.property
    def e_stop(self):
        """Message field 'e_stop'."""
        return self._e_stop

    @e_stop.setter
    def e_stop(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'e_stop' field must be of type 'bool'"
        self._e_stop = value

    @builtins.property
    def cmd_forward(self):
        """Message field 'cmd_forward'."""
        return self._cmd_forward

    @cmd_forward.setter
    def cmd_forward(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_forward' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_forward' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_forward = value

    @builtins.property
    def cmd_lateral(self):
        """Message field 'cmd_lateral'."""
        return self._cmd_lateral

    @cmd_lateral.setter
    def cmd_lateral(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_lateral' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_lateral' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_lateral = value

    @builtins.property
    def cmd_throttle(self):
        """Message field 'cmd_throttle'."""
        return self._cmd_throttle

    @cmd_throttle.setter
    def cmd_throttle(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_throttle' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_throttle' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_throttle = value

    @builtins.property
    def thruster(self):
        """Message field 'thruster'."""
        return self._thruster

    @thruster.setter
    def thruster(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float32, \
                "The 'thruster' numpy.ndarray() must have the dtype of 'numpy.float32'"
            assert value.size == 6, \
                "The 'thruster' numpy.ndarray() must have a size of 6"
            self._thruster = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 6 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'thruster' field must be a set or sequence with length 6 and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._thruster = numpy.array(value, dtype=numpy.float32)

    @builtins.property
    def cmd_yaw(self):
        """Message field 'cmd_yaw'."""
        return self._cmd_yaw

    @cmd_yaw.setter
    def cmd_yaw(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_yaw' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_yaw' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_yaw = value

    @builtins.property
    def cmd_pitch(self):
        """Message field 'cmd_pitch'."""
        return self._cmd_pitch

    @cmd_pitch.setter
    def cmd_pitch(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_pitch' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_pitch' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_pitch = value

    @builtins.property
    def cmd_roll(self):
        """Message field 'cmd_roll'."""
        return self._cmd_roll

    @cmd_roll.setter
    def cmd_roll(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cmd_roll' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cmd_roll' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cmd_roll = value

    @builtins.property
    def mode(self):
        """Message field 'mode'."""
        return self._mode

    @mode.setter
    def mode(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'mode' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'mode' field must be an integer in [-2147483648, 2147483647]"
        self._mode = value

    @builtins.property
    def state(self):
        """Message field 'state'."""
        return self._state

    @state.setter
    def state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'state' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'state' field must be an integer in [-2147483648, 2147483647]"
        self._state = value

    @builtins.property
    def arming(self):
        """Message field 'arming'."""
        return self._arming

    @arming.setter
    def arming(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'arming' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'arming' field must be an integer in [-2147483648, 2147483647]"
        self._arming = value

    @builtins.property
    def mission_state(self):
        """Message field 'mission_state'."""
        return self._mission_state

    @mission_state.setter
    def mission_state(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'mission_state' field must be of type 'int'"
            assert value >= -2147483648 and value < 2147483648, \
                "The 'mission_state' field must be an integer in [-2147483648, 2147483647]"
        self._mission_state = value

    @builtins.property
    def left_x(self):
        """Message field 'left_x'."""
        return self._left_x

    @left_x.setter
    def left_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'left_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'left_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._left_x = value

    @builtins.property
    def left_y(self):
        """Message field 'left_y'."""
        return self._left_y

    @left_y.setter
    def left_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'left_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'left_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._left_y = value

    @builtins.property
    def right_x(self):
        """Message field 'right_x'."""
        return self._right_x

    @right_x.setter
    def right_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'right_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'right_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._right_x = value

    @builtins.property
    def right_y(self):
        """Message field 'right_y'."""
        return self._right_y

    @right_y.setter
    def right_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'right_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'right_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._right_y = value

    @builtins.property
    def l2(self):
        """Message field 'l2'."""
        return self._l2

    @l2.setter
    def l2(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'l2' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'l2' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._l2 = value

    @builtins.property
    def r2(self):
        """Message field 'r2'."""
        return self._r2

    @r2.setter
    def r2(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'r2' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'r2' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._r2 = value

    @builtins.property
    def dpad_x(self):
        """Message field 'dpad_x'."""
        return self._dpad_x

    @dpad_x.setter
    def dpad_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dpad_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dpad_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dpad_x = value

    @builtins.property
    def dpad_y(self):
        """Message field 'dpad_y'."""
        return self._dpad_y

    @dpad_y.setter
    def dpad_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'dpad_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'dpad_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._dpad_y = value

    @builtins.property
    def cross(self):
        """Message field 'cross'."""
        return self._cross

    @cross.setter
    def cross(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'cross' field must be of type 'bool'"
        self._cross = value

    @builtins.property
    def circle(self):
        """Message field 'circle'."""
        return self._circle

    @circle.setter
    def circle(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'circle' field must be of type 'bool'"
        self._circle = value

    @builtins.property
    def triangle(self):
        """Message field 'triangle'."""
        return self._triangle

    @triangle.setter
    def triangle(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'triangle' field must be of type 'bool'"
        self._triangle = value

    @builtins.property
    def square(self):
        """Message field 'square'."""
        return self._square

    @square.setter
    def square(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'square' field must be of type 'bool'"
        self._square = value

    @builtins.property
    def l1(self):
        """Message field 'l1'."""
        return self._l1

    @l1.setter
    def l1(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'l1' field must be of type 'bool'"
        self._l1 = value

    @builtins.property
    def r1(self):
        """Message field 'r1'."""
        return self._r1

    @r1.setter
    def r1(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'r1' field must be of type 'bool'"
        self._r1 = value

    @builtins.property
    def l2_btn(self):
        """Message field 'l2_btn'."""
        return self._l2_btn

    @l2_btn.setter
    def l2_btn(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'l2_btn' field must be of type 'bool'"
        self._l2_btn = value

    @builtins.property
    def r2_btn(self):
        """Message field 'r2_btn'."""
        return self._r2_btn

    @r2_btn.setter
    def r2_btn(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'r2_btn' field must be of type 'bool'"
        self._r2_btn = value

    @builtins.property
    def select(self):
        """Message field 'select'."""
        return self._select

    @select.setter
    def select(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'select' field must be of type 'bool'"
        self._select = value

    @builtins.property
    def start(self):
        """Message field 'start'."""
        return self._start

    @start.setter
    def start(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'start' field must be of type 'bool'"
        self._start = value

    @builtins.property
    def l3(self):
        """Message field 'l3'."""
        return self._l3

    @l3.setter
    def l3(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'l3' field must be of type 'bool'"
        self._l3 = value

    @builtins.property
    def r3(self):
        """Message field 'r3'."""
        return self._r3

    @r3.setter
    def r3(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'r3' field must be of type 'bool'"
        self._r3 = value

    @builtins.property
    def home(self):
        """Message field 'home'."""
        return self._home

    @home.setter
    def home(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'home' field must be of type 'bool'"
        self._home = value

    @builtins.property
    def controller_handler(self):
        """Message field 'controller_handler'."""
        return self._controller_handler

    @controller_handler.setter
    def controller_handler(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'controller_handler' field must be of type 'int'"
            assert value >= -128 and value < 128, \
                "The 'controller_handler' field must be an integer in [-128, 127]"
        self._controller_handler = value

    @builtins.property
    def gripper(self):
        """Message field 'gripper'."""
        return self._gripper

    @gripper.setter
    def gripper(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float32, \
                "The 'gripper' numpy.ndarray() must have the dtype of 'numpy.float32'"
            assert value.size == 2, \
                "The 'gripper' numpy.ndarray() must have a size of 2"
            self._gripper = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 2 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'gripper' field must be a set or sequence with length 2 and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._gripper = numpy.array(value, dtype=numpy.float32)
