from .parse import *
import re

class Param(object):
    mapping = {}

    def __init__(self, plugin, node):
        if node.tag != 'param':
            raise ValueError('expected <param>, got <%s>' % node.tag)
        self.plugin = plugin
        self.name = node.attrib['name']
        if self.name == '':
            raise ValueError('attribute "name" of <param> cannot be empty')
        if self.name.startswith('_'):
            raise ValueError('attribute "name" of <param> cannot start with underscore')

        self.description = read_description(node, self.plugin.name)

        if 'type' not in node.attrib:
            raise ValueError('attribute "type" is missing in <param>')
        self.dtype = node.attrib['type']

        self.ctype_base = self.dtype

        self.nullable = read_bool(node, 'nullable')

        self.default = node.attrib.get('default', None)

        self.skip = read_bool(node, 'skip')

        self.write_in = True
        self.write_out = True

        self.storage = node.attrib.get('storage')

    def typetag(self):
        return 'TypeTag'

    def mandatory(self):
        return self.default is None

    def optional(self):
        return self.default is not None

    def ctype(self):
        if self.nullable: return 'std::optional< %s >' % self.ctype_base
        else: return self.ctype_base

    def htype(self):
        return self.dtype

    def cdefault(self):
        if self.nullable and self.default == 'nil': return 'std::nullopt'
        return self.default

    def hdefault(self):
        return self.default

    @staticmethod
    def register_type(dtype, clazz):
        Param.mapping[dtype] = clazz

    _ARRAY_TYPE_RE = re.compile(r'([A-Za-z_]\w*)(?:\[([^\]]*)\])?$')

    @staticmethod
    def parse_array_type(type_spec: str):
        """
        Parse an array type specification like:
            'int'           -> ('int',    False, 0, -1)   # scalar, not an array
            'int[]'         -> ('int',    True,  0, -1)   # array, unbounded
            'int[*]'        -> ('int',    True,  0, -1)   # array, unbounded
            'float[4]'      -> ('float',  True,  4,  4)   # array, exact size
            'string[2..*]'  -> ('string', True,  2, -1)   # array, lower bound, unbounded
            'int[1..5]'     -> ('int',    True,  1,  5)   # array, bounded range

        Returns (item_type, is_array, min_size, max_size), with max_size == -1
        meaning "unbounded" (matching ParamTable's sentinel). For scalar types
        (is_array == False) min/max are reported as (0, -1) but are meaningless —
        check is_array before using them.
        """

        m = Param._ARRAY_TYPE_RE.fullmatch(type_spec.strip())
        if not m:
            raise ValueError(f"invalid array type: {type_spec!r}")

        item_type, size_spec = m.group(1), m.group(2)
        is_array = size_spec is not None          # [] or [..] present?
        if not is_array:
            return item_type, False, 0, -1

        # Defaults mirror ParamTable.__init__
        min_size, max_size = 0, -1

        size_spec = size_spec.strip()
        if size_spec:                              # non-empty brackets
            parts = [p.strip() for p in size_spec.split('..')]
            if len(parts) == 2:
                if parts[0] == '' or parts[1] == '':
                    raise ValueError(f"both bounds required in {size_spec!r}")
                min_size = int(parts[0])
                max_size = -1 if parts[1] == '*' else int(parts[1])
            elif parts[0] != '*':
                min_size = max_size = int(parts[0])
            # parts == ['*']: keep defaults (0, -1)

        if min_size < 0:
            raise ValueError(f"min size must be non-negative: {min_size}")
        if max_size != -1 and max_size < min_size:
            raise ValueError(f"max size {max_size} < min size {min_size}")

        return item_type, True, min_size, max_size

    @staticmethod
    def factory(plugin, node):
        if 'type' not in node.attrib:
            raise ValueError('attribute "type" is missing in <param>')

        dtype: str = node.attrib['type']
        kwargs = {}

        itype, is_array, size_min, size_max = Param.parse_array_type(dtype)
        if is_array:
            dtype = f'{itype}[]'
            kwargs.update(item_type=itype, size_min=size_min, size_max=size_max)

        if dtype not in Param.mapping:
            print('ERROR: type "{}" not found in mapping; valid types are: {}'.format(dtype, ', '.join('"%s"' % k for k in Param.mapping.keys())))

        return Param.mapping[dtype](plugin, node, **kwargs)

    def declaration(self):
        return '{} {}'.format(self.ctype(), self.name)

    def declaration_with_default(self):
        return self.declaration() + (' = {}'.format(self.cdefault()) if self.cdefault() else '')

class ParamInt(Param):
    def __init__(self, plugin, node):
        super(ParamInt, self).__init__(plugin, node)

    def typetag(self):
        return 'TypeTag_int'

    def htype(self):
        return 'int'

class ParamLong(Param):
    def __init__(self, plugin, node):
        super(ParamLong, self).__init__(plugin, node)
        self.ctype_base = 'long long'

    def typetag(self):
        return 'TypeTag_long'

    def htype(self):
        return 'int'

class ParamHandle(Param):
    def __init__(self, plugin, node):
        super(ParamHandle, self).__init__(plugin, node)
        self.ctype_base = 'sim::handleproperty_t'

    def typetag(self):
        return 'TypeTag_handle'

    def htype(self):
        return 'handle'

class ParamFloat(Param):
    def __init__(self, plugin, node):
        super(ParamFloat, self).__init__(plugin, node)

    def typetag(self):
        return 'TypeTag_float'

    def htype(self):
        return 'float'

class ParamDouble(Param):
    def __init__(self, plugin, node):
        super(ParamDouble, self).__init__(plugin, node)

    def typetag(self):
        return 'TypeTag_double'

    def htype(self):
        return 'float'

class ParamString(Param):
    def __init__(self, plugin, node):
        super(ParamString, self).__init__(plugin, node)
        self.ctype_base = 'std::string'

    def typetag(self):
        return 'TypeTag_string'

class ParamBuffer(Param):
    def __init__(self, plugin, node):
        super(ParamBuffer, self).__init__(plugin, node)
        self.ctype_base = 'std::string'

    def typetag(self):
        return 'TypeTag_buffer'

class ParamFunc(Param):
    def __init__(self, plugin, node):
        super(ParamFunc, self).__init__(plugin, node)
        self.ctype_base = 'std::string'

    def typetag(self):
        return 'TypeTag_func'

class ParamBool(Param):
    def __init__(self, plugin, node):
        super(ParamBool, self).__init__(plugin, node)

    def typetag(self):
        return 'TypeTag_bool'

class ParamTable(Param):
    DEPRECATED = False

    def __init__(self, plugin, node):
        super(ParamTable, self).__init__(plugin, node)

        if ParamTable.DEPRECATED:
            print('WARNING: param type "table" is deprecated; use one of: ' + ', '.join('"%s"' % k for k in Param.mapping.keys() if k.endswith('[]')))

        self.itype = node.attrib.get('item-type', None)
        if self.itype is not None:
            self.ctype_base = 'std::vector< %s >' % self.item_dummy().ctype()
        else:
            self.ctype_base = 'void *'

        self.minsize = 0
        self.maxsize = -1
        self.size = node.attrib.get('size', '')
        if self.size:
            sizecomp = self.size.split('..')
            if len(sizecomp) == 2:
                self.minsize = int(sizecomp[0])
                self.maxsize = -1 if sizecomp[1] == '*' else int(sizecomp[1])
            elif len(sizecomp) == 1 and sizecomp[0] != '*':
                self.minsize = self.maxsize = int(sizecomp[0])
        if self.minsize < 0:
            raise ValueError('Invalid min-size: cannot be negative')

        if self.itype is None:
            self.write_in = False
            self.write_out = False

    def typetag(self):
        return f'TypeTag_table<{self.item_dummy().typetag()}>'

    def item_dummy(self):
        n = type('dummyNode', (object,), dict(
            tag = 'param',
            attrib = {'name': 'dummy', 'type': self.itype},
            find = lambda _: None, # called by parse.read_description
        ))
        return Param.factory(self.plugin, n)

    def htype(self):
        if self.itype:
            return f'{self.item_dummy().htype()}[{self.size}]'
        elif self.size:
            return f'any[{self.size}]'
        else:
            return 'map'

class ParamArray(Param):
    def __init__(self, plugin, node, item_type: str | None, size_min: int = 0, size_max: int = -1):
        super(ParamArray, self).__init__(plugin, node)
        self.itype = item_type

        self.minsize = size_min
        self.maxsize = size_max
        #self.size = ...
        if self.minsize < 0:
            raise ValueError('Invalid min-size: cannot be negative')

        if self.itype is None:
            self.write_in = False
            self.write_out = False

        # A fixed-size array, e.g. float[12], is stored as std::array<float, 12>;
        # all other arrays (unbounded or variable-size) are stored as std::vector.
        if self.itype is not None and self.minsize == self.maxsize:
            self.ctype_base = 'std::array< %s, %d >' % (self.item_dummy().ctype(), self.minsize)
        else:
            self.ctype_base = 'std::vector< %s >' % self.item_dummy().ctype()

    @property
    def size(self):
        if (self.minsize, self.maxsize) == (0, -1): return ''
        if self.minsize == self.maxsize: return str(self.minsize)
        return f'{self.minsize}..{"*" if self.maxsize == -1 else self.maxsize}'

    def typetag(self):
        return f'TypeTag_table<{self.item_dummy().typetag()}>'

    def item_dummy(self):
        n = type('dummyNode', (object,), dict(
            tag = 'param',
            attrib = {'name': 'dummy', 'type': self.itype},
            find = lambda _: None, # called by parse.read_description
        ))
        return Param.factory(self.plugin, n)

    def htype(self):
        if self.itype:
            return f'{self.item_dummy().htype()}[{self.size}]'
        elif self.size:
            return f'any[{self.size}]'
        else:
            return 'map'

class ParamStruct(Param):
    def __init__(self, plugin, node, name):
        super(ParamStruct, self).__init__(plugin, node)
        self.structname = name

    def typetag(self):
        return 'TypeTag_struct'

    def htype(self):
        return 'map'

class ParamGrid(Param):
    def __init__(self, plugin, node):
        super(ParamGrid, self).__init__(plugin, node)
        self.size = node.attrib.get('size', '')
        self.itype = node.attrib.get('item-type', None)
        valid_itypes = ('int', 'float', 'double', 'long')
        if self.itype is None or self.itype not in valid_itypes:
            raise ValueError(f'Attribute "item-type" must be one of: {", ".join(valid_itypes)}')
        self.ctype_base = 'Grid< %s >' % self.itype

    def typetag(self):
        return f'TypeTag_grid<{self.item_dummy().typetag()}>'

    def item_dummy(self):
        n = type('dummyNode', (object,), dict(tag='param', attrib={'name': 'dummy', 'type': self.itype}))
        return Param.factory(self.plugin, n)

class ParamVector3(Param):
    def __init__(self, plugin, node):
        super(ParamVector3, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'Eigen::Vector3d'
        else:
            self.ctype_base = 'std::array<double, 3>'

    def typetag(self):
        return 'TypeTag_vector3'

class ParamVector(Param):
    def __init__(self, plugin, node):
        super(ParamVector, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'Eigen::VectorXd'
        else:
            self.ctype_base = 'std::vector<double>'

    def typetag(self):
        return 'TypeTag_vector'

class ParamMatrix(Param):
    def __init__(self, plugin, node):
        super(ParamMatrix, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'Eigen::MatrixXd'
        else:
            self.ctype_base = 'std::pair<std::array<int, 2>, std::vector<double>>'

    def typetag(self):
        return 'TypeTag_matrix'

class ParamQuaternion(Param):
    def __init__(self, plugin, node):
        super(ParamQuaternion, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'Eigen::Quaterniond'
        else:
            self.ctype_base = 'std::array<double, 4>'

    def typetag(self):
        return 'TypeTag_quaternion'

class ParamPose(Param):
    def __init__(self, plugin, node):
        super(ParamPose, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'std::pair<Eigen::Vector3d, Eigen::Quaterniond>'
        else:
            self.ctype_base = 'std::pair<std::array<double, 3>, std::array<double, 4>>'

    def typetag(self):
        return 'TypeTag_pose'

class ParamColor(Param):
    def __init__(self, plugin, node):
        super(ParamColor, self).__init__(plugin, node)
        if self.storage == 'eigen':
            self.ctype_base = 'Eigen::Vector4f'
        else:
            self.ctype_base = 'std::array<float, 4>'

    def typetag(self):
        return 'TypeTag_color'

Param.register_type('any', Param)
Param.register_type('int', ParamInt)
Param.register_type('long', ParamLong)
Param.register_type('handle', ParamHandle)
Param.register_type('float', ParamFloat)
Param.register_type('double', ParamDouble)
Param.register_type('string', ParamString)
Param.register_type('buffer', ParamBuffer)
Param.register_type('func', ParamFunc)
Param.register_type('bool', ParamBool)
Param.register_type('table', ParamTable)
Param.register_type('any[]', ParamArray)
Param.register_type('int[]', ParamArray)
Param.register_type('long[]', ParamArray)
Param.register_type('handle[]', ParamArray)
Param.register_type('float[]', ParamArray)
Param.register_type('double[]', ParamArray)
Param.register_type('string[]', ParamArray)
Param.register_type('grid', ParamGrid)
Param.register_type('vector3', ParamVector3)
Param.register_type('vector', ParamVector)
Param.register_type('matrix', ParamMatrix)
Param.register_type('quaternion', ParamQuaternion)
Param.register_type('pose', ParamPose)
Param.register_type('color', ParamColor)
