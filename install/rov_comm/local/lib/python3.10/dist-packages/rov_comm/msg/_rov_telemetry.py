# generated from rosidl_generator_py/resource/_idl.py.em
# with input from rov_comm:msg/RovTelemetry.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_RovTelemetry(type):
    """Metaclass of message 'RovTelemetry'."""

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
                'rov_comm.msg.RovTelemetry')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__rov_telemetry
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__rov_telemetry
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__rov_telemetry
            cls._TYPE_SUPPORT = module.type_support_msg__msg__rov_telemetry
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__rov_telemetry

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


class RovTelemetry(metaclass=Metaclass_RovTelemetry):
    """Message class 'RovTelemetry'."""

    __slots__ = [
        '_header',
        '_pos_x',
        '_pos_y',
        '_pos_z',
        '_heading',
        '_depth',
        '_roll',
        '_pitch',
        '_battery_v',
        '_battery_pct',
        '_mission_state',
        '_arm_status',
        '_rs_pos_x',
        '_rs_pos_y',
        '_rs_pos_z',
        '_rs_roll',
        '_rs_pitch',
        '_rs_yaw',
        '_rs_valid',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'pos_x': 'float',
        'pos_y': 'float',
        'pos_z': 'float',
        'heading': 'float',
        'depth': 'float',
        'roll': 'float',
        'pitch': 'float',
        'battery_v': 'float',
        'battery_pct': 'float',
        'mission_state': 'int32',
        'arm_status': 'boolean',
        'rs_pos_x': 'float',
        'rs_pos_y': 'float',
        'rs_pos_z': 'float',
        'rs_roll': 'float',
        'rs_pitch': 'float',
        'rs_yaw': 'float',
        'rs_valid': 'boolean',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('int32'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        self.pos_x = kwargs.get('pos_x', float())
        self.pos_y = kwargs.get('pos_y', float())
        self.pos_z = kwargs.get('pos_z', float())
        self.heading = kwargs.get('heading', float())
        self.depth = kwargs.get('depth', float())
        self.roll = kwargs.get('roll', float())
        self.pitch = kwargs.get('pitch', float())
        self.battery_v = kwargs.get('battery_v', float())
        self.battery_pct = kwargs.get('battery_pct', float())
        self.mission_state = kwargs.get('mission_state', int())
        self.arm_status = kwargs.get('arm_status', bool())
        self.rs_pos_x = kwargs.get('rs_pos_x', float())
        self.rs_pos_y = kwargs.get('rs_pos_y', float())
        self.rs_pos_z = kwargs.get('rs_pos_z', float())
        self.rs_roll = kwargs.get('rs_roll', float())
        self.rs_pitch = kwargs.get('rs_pitch', float())
        self.rs_yaw = kwargs.get('rs_yaw', float())
        self.rs_valid = kwargs.get('rs_valid', bool())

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
        if self.pos_x != other.pos_x:
            return False
        if self.pos_y != other.pos_y:
            return False
        if self.pos_z != other.pos_z:
            return False
        if self.heading != other.heading:
            return False
        if self.depth != other.depth:
            return False
        if self.roll != other.roll:
            return False
        if self.pitch != other.pitch:
            return False
        if self.battery_v != other.battery_v:
            return False
        if self.battery_pct != other.battery_pct:
            return False
        if self.mission_state != other.mission_state:
            return False
        if self.arm_status != other.arm_status:
            return False
        if self.rs_pos_x != other.rs_pos_x:
            return False
        if self.rs_pos_y != other.rs_pos_y:
            return False
        if self.rs_pos_z != other.rs_pos_z:
            return False
        if self.rs_roll != other.rs_roll:
            return False
        if self.rs_pitch != other.rs_pitch:
            return False
        if self.rs_yaw != other.rs_yaw:
            return False
        if self.rs_valid != other.rs_valid:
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
    def pos_x(self):
        """Message field 'pos_x'."""
        return self._pos_x

    @pos_x.setter
    def pos_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'pos_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'pos_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._pos_x = value

    @builtins.property
    def pos_y(self):
        """Message field 'pos_y'."""
        return self._pos_y

    @pos_y.setter
    def pos_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'pos_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'pos_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._pos_y = value

    @builtins.property
    def pos_z(self):
        """Message field 'pos_z'."""
        return self._pos_z

    @pos_z.setter
    def pos_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'pos_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'pos_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._pos_z = value

    @builtins.property
    def heading(self):
        """Message field 'heading'."""
        return self._heading

    @heading.setter
    def heading(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'heading' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'heading' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._heading = value

    @builtins.property
    def depth(self):
        """Message field 'depth'."""
        return self._depth

    @depth.setter
    def depth(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'depth' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'depth' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._depth = value

    @builtins.property
    def roll(self):
        """Message field 'roll'."""
        return self._roll

    @roll.setter
    def roll(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'roll' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'roll' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._roll = value

    @builtins.property
    def pitch(self):
        """Message field 'pitch'."""
        return self._pitch

    @pitch.setter
    def pitch(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'pitch' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'pitch' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._pitch = value

    @builtins.property
    def battery_v(self):
        """Message field 'battery_v'."""
        return self._battery_v

    @battery_v.setter
    def battery_v(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'battery_v' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'battery_v' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._battery_v = value

    @builtins.property
    def battery_pct(self):
        """Message field 'battery_pct'."""
        return self._battery_pct

    @battery_pct.setter
    def battery_pct(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'battery_pct' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'battery_pct' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._battery_pct = value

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
    def arm_status(self):
        """Message field 'arm_status'."""
        return self._arm_status

    @arm_status.setter
    def arm_status(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'arm_status' field must be of type 'bool'"
        self._arm_status = value

    @builtins.property
    def rs_pos_x(self):
        """Message field 'rs_pos_x'."""
        return self._rs_pos_x

    @rs_pos_x.setter
    def rs_pos_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_pos_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_pos_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_pos_x = value

    @builtins.property
    def rs_pos_y(self):
        """Message field 'rs_pos_y'."""
        return self._rs_pos_y

    @rs_pos_y.setter
    def rs_pos_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_pos_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_pos_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_pos_y = value

    @builtins.property
    def rs_pos_z(self):
        """Message field 'rs_pos_z'."""
        return self._rs_pos_z

    @rs_pos_z.setter
    def rs_pos_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_pos_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_pos_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_pos_z = value

    @builtins.property
    def rs_roll(self):
        """Message field 'rs_roll'."""
        return self._rs_roll

    @rs_roll.setter
    def rs_roll(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_roll' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_roll' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_roll = value

    @builtins.property
    def rs_pitch(self):
        """Message field 'rs_pitch'."""
        return self._rs_pitch

    @rs_pitch.setter
    def rs_pitch(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_pitch' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_pitch' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_pitch = value

    @builtins.property
    def rs_yaw(self):
        """Message field 'rs_yaw'."""
        return self._rs_yaw

    @rs_yaw.setter
    def rs_yaw(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'rs_yaw' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'rs_yaw' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._rs_yaw = value

    @builtins.property
    def rs_valid(self):
        """Message field 'rs_valid'."""
        return self._rs_valid

    @rs_valid.setter
    def rs_valid(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'rs_valid' field must be of type 'bool'"
        self._rs_valid = value
