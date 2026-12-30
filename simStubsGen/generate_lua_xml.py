import argparse
import re
import sys
import xml.etree.ElementTree as ET
from parse import parse

parser = argparse.ArgumentParser(description='Generate xml from lua functions annotated with doc-strings.')

parser.add_argument('--xml-file', type=str, default=None, help='the callbacks.xml file')
parser.add_argument('--lua-file', action='append', type=str, default=None, help='the lua file')
parser.add_argument('--xml-output-file', type=str, default=None, help='the output lua.xml file')
parser.add_argument("--verbose", help='print verbose messages', action='store_true')
parser.add_argument("--dry-run", help='don\'t write any output file', action='store_true')
args = parser.parse_args()

if args is False:
    SystemExit

plugin = parse(args.xml_file)

fun = None
ins, outs = [], []
cats = []

def lua_literal(value):
    """Render a parsed value as a Lua literal for the XML default attribute."""
    if isinstance(value, bool):
        return 'true' if value else 'false'
    if value is None:
        return 'nil'
    if isinstance(value, (int, float)):
        return repr(value)
    if isinstance(value, str):
        escaped = (value.replace('\\', '\\\\')
                        .replace('"', '\\"')
                        .replace('\n', '\\n')
                        .replace('\r', '\\r')
                        .replace('\t', '\\t'))
        return f'"{escaped}"'
    if isinstance(value, list):
        return '{' + ', '.join(lua_literal(v) for v in value) + '}'
    if isinstance(value, dict):
        items = []
        for k, v in value.items():
            if isinstance(k, str) and re.fullmatch(r'[a-zA-Z_]\w*', k):
                key = k
            else:
                key = f'[{lua_literal(k)}]'
            items.append(f'{key}={lua_literal(v)}')
        return '{' + ', '.join(items) + '}'
    raise ValueError(f"Cannot render Lua literal for value: {value!r}")

def output():
    if fun:
        if args.verbose:
            print('.')
        f, tagopts, fdesc = fun
        cmd = ET.SubElement(root, 'command')
        cmd.attrib['name'] = f
        for k, v in tagopts.items():
            cmd.attrib[k.replace('_', '-')] = str(v).lower() if isinstance(v, bool) else str(v)
        if fdesc:
            d = ET.SubElement(cmd, 'description')
            d.text = fdesc
        if cats:
            cs = ET.SubElement(cmd, 'categories')
            for cat in cats:
                c = ET.SubElement(cs, 'category', name=cat)
        pars = ET.SubElement(cmd, 'params')
        rets = ET.SubElement(cmd, 'return')
        for (src, parent) in ((ins, pars), (outs, rets)):
            for (typeSpec, name, description) in src:
                p = ET.SubElement(parent, 'param')
                p.attrib['name'] = str(name)
                p.attrib['type'] = str(typeSpec['type'])
                if 'item_type' in typeSpec:
                    p.attrib['item-type'] = str(typeSpec['item_type'])
                if 'size' in typeSpec:
                    p.attrib['size'] = str(typeSpec["size"])
                if 'nullable' in typeSpec:
                    p.attrib['nullable'] = str(typeSpec["nullable"]).lower()
                if 'default' in typeSpec:
                    p.attrib['default'] = lua_literal(typeSpec["default"])
                if 'default_nil' in typeSpec:
                    p.attrib['default'] = 'nil'
                if description:
                    d = ET.SubElement(p, 'description')
                    d.text = description

def parse_lua_table(lua_str):
    """Parses a subset of Lua table literals into Python dictionaries."""

    lua_str = lua_str.strip()

    if not lua_str.startswith("{") or not lua_str.endswith("}"):
        raise ValueError("Invalid Lua table format: " + lua_str)

    def parse_table(s, index=0):
        """Recursive function to parse Lua tables."""
        result = {}
        array = []
        key = None
        i = index + 1  # Skip the opening '{'

        def add_value(v):
            nonlocal key
            if key is not None:
                result[key] = v
                key = None
            else:
                array.append(v)

        while i < len(s):
            char = s[i]

            if char in " \t\r\n":
                i += 1  # Skip whitespace
                continue

            if char == "}":
                if key is not None:
                    raise ValueError(f"Missing value for key: '{key}'")
                if array and not result:
                    return array, i + 1  # Skip closing '}'
                for n, v in enumerate(array, 1):
                    result[n] = v
                return result, i + 1  # Skip closing '}'

            if char == "{":
                value, i = parse_table(s, i)
                add_value(value)
                continue

            match = re.match(r"([a-zA-Z_]\w*)\s*=", s[i:])
            if match and key is None:  # Found a key
                key = match.group(1)
                i += match.end()
                continue

            match = re.match(r"-?(?:(?:\d+(?:\.\d*)?)|(?:\.\d+))(?:[eE][+-]?\d+)?", s[i:])
            if match:  # Found a number
                token = match.group()
                value = float(token) if any(c in token for c in ".eE") else int(token)
                i += match.end()
                add_value(value)
                continue

            if s.startswith("true", i):
                i += 4
                add_value(True)
                continue

            if s.startswith("false", i):
                i += 5
                add_value(False)
                continue

            if s.startswith("nil", i):
                i += 3
                add_value(None)
                continue

            if s.startswith(('"', "'"), i):
                quote = s[i]
                i += 1
                chars = []
                while i < len(s):
                    if s[i] == '\\' and i + 1 < len(s):
                        escapes = {'n': '\n', 'r': '\r', 't': '\t',
                                   '\\': '\\', '"': '"', "'": "'"}
                        chars.append(escapes.get(s[i + 1], s[i + 1]))
                        i += 2
                    elif s[i] == quote:
                        i += 1
                        break
                    else:
                        chars.append(s[i])
                        i += 1
                else:
                    raise ValueError("Unterminated string literal")
                add_value(''.join(chars))
                continue

            if char == ",":
                i += 1  # Skip comma
                continue

            raise ValueError(f"Unexpected character at index {i}: '{char}'")

        raise ValueError("Unexpected end of input")

    parsed_table, _ = parse_table(lua_str)
    return parsed_table


root = ET.Element('plugin')
root.attrib['name'] = plugin.name
if plugin.version:
    root.attrib['version'] = str(plugin.version)


for lua_file in args.lua_file or []:
    def error(msg):
        global args, lineno
        print(f'{lua_file}:{lineno}: {msg}')
        sys.exit(2)


    with open(lua_file, 'r') as f:
        for lineno, line in enumerate(f):
            lineno += 1
            try:
                if m := re.match(r'\s*--\s*@((\w+)\b\s*(\{[^\s]*\})?)\s*(.*?)\s*$', line):
                    _, tag, tagopts, line = m.groups()
                    tagopts = parse_lua_table(tagopts) if tagopts else {}

                    if tag in ('func', 'fun'):
                        if m := re.match(r'(\S+)\s*(.*?)\s*$', line):
                            name, description = m.groups()
                            fun = (name, tagopts, description)
                            if args.verbose:
                                print(f'fun={name}{tagopts}, {description}')
                        else:
                            error('bad arguments: must be: @func <funcName> [description]')
                    elif tag in ('arg', 'ret'):
                        if tagopts:
                            # was in the form @arg {typespec...} name [descr]
                            if m := re.match(r'(\w+)\s*(.*?)$', line):
                                name, description = m.groups()
                                typeSpec = tagopts
                            else:
                                error(f'bad arguments: must be: @{tag} <typeSpec> <name> [description]')
                        else:
                            # was in the form @arg simpletype name [descr]
                            # simpletype may include an array suffix:
                            #   float[], float[3], float[3..*], float[4..7], float[*]
                            if m := re.match(
                                r'(\w+(?:\[(?:\*|\d+(?:\.\.(?:\d+|\*))?)?\])?)'
                                r'\s+(\w+)\s*(.*?)$',
                                line,
                            ):
                                dtype, name, description = m.groups()
                                typeSpec = {'type': dtype}
                            elif m := re.match(r'table\.(\w+)\s+(\w+)\s*(.*?)$', line):
                                itype, name, description = m.groups()
                                typeSpec = {'type': 'table', 'item_type': itype}
                            else:
                                error(f'bad arguments: must be: @{tag} <typeSpec> <name> [description]')
                        if not all(k in ('type', 'item_type', 'default', 'default_nil', 'size', 'nullable') for k in typeSpec):
                            error(f'bad key in typeSpec: {", ".join(typeSpec.keys())}')
                        if tag == 'arg':
                            ins.append((typeSpec, name, description))
                            if args.verbose:
                                print(f'arg={typeSpec}, {name}, {description}')
                        elif tag == 'ret':
                            outs.append((typeSpec, name, description))
                            if args.verbose:
                                print(f'ret={typeSpec}, {name}, {description}')
                    elif tag == 'cats':
                        cats = [x.strip() for x in line.split(',')]
                        if args.verbose:
                            print(f'cats={cats}')
                    else:
                        error(f'unknown tag: @{tag}')
                else:
                    output()
                    fun = None
                    ins, outs = [], []
                    cats = []
            except Exception as e:
                raise Exception(f'error at {lua_file}:{lineno}: {e!s}')
        output()

tree = ET.ElementTree(root)
if not args.dry_run:
    tree.write(args.xml_output_file, encoding='utf-8', xml_declaration=True)
if args.dry_run:
    from xml.dom.minidom import parseString
    print(parseString(ET.tostring(root,'utf-8')).toprettyxml(indent="  "))
