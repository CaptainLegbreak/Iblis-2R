"""How a variable's start value is written in source: text(type, its first bytes in the image). tools/datadefs.py uses it."""
import struct

FORMAT = {'int': '<i', 'unsigned int': '<I', 'float': '<f', 'double': '<d', 'bool': '<?', 'char': '<b', 'unsigned char': '<B', 'short': '<h',
          'unsigned short': '<H', 'long long': '<q', 'unsigned long long': '<Q', 'unsigned __int64': '<Q', '__int64': '<q', 'long': '<i',
          'unsigned long': '<I', 'volatile long': '<i', 'volatile long long': '<q'}


def text(t, raw):
    f = FORMAT[t.replace('const ', '')]
    v = struct.unpack(f, raw[:struct.calcsize(f)])[0]
    if f == '<?':
        return 'true' if v else 'false'
    if f == '<f':
        s = next(s for s in ('%.*g' % (k, v) for k in range(1, 10)) if struct.pack('<f', float(s)) == raw[:4])
        return (s if '.' in s or 'e' in s else s + '.0') + 'f'
    if f == '<d':
        return repr(v)
    return hex(v) if abs(v) > 0xFFFF else str(v)
