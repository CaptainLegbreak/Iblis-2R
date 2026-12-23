# addfix.py VA: set an AddDesc candidate's .pb.cc path, .proto name, #line numbers and descriptor size from the original
import sys, os, re, subprocess
os.chdir('/home/claude/iblis-2r')
va = sys.argv[1].upper().replace('0X', '')
f = f'work/{va}/candidate.cpp'; src = open(f).read()
dis = subprocess.run(['python3', '/home/claude/scripts/sdis.py', va], capture_output=True, text=True).stdout.splitlines()
size = None
for i, l in enumerate(dis):
    if 'sub_0000000140A808C0' in l or '140a808c0' in l:
        for j in range(i - 1, max(i - 6, 0), -1):
            m = re.search(r'mov edx, (0x[0-9a-f]+)', dis[j])
            if m: size = int(m.group(1), 16); break
        break
lines = [int(m.group(1), 16) for l in dis for m in [re.search(r'mov dword ptr \[rbp - 0x[0-9a-f]+\], (0x[0-9a-f]+)$', l.split(';')[0].strip())] if m]
fs = subprocess.run(['python3', '-I', '/home/claude/scripts/fstrings.py', va, '5000'], capture_output=True, text=True).stdout
path = re.search(r"'(D:.*?\.pb\.cc)'", fs); proto = re.search(r"'([\w./]+\.proto)'", fs)
if path:
    p = path.group(1)
    src = re.sub(r'(#line \d+ )"D:[^"]*\.pb\.cc"', lambda m: m.group(1) + '"' + p + '"', src)
if proto:
    src = re.sub(r'"[\w./]+\.proto"', '"' + proto.group(1) + '"', src)
ls = re.findall(r'^#line (\d+)', src, re.M)
if lines and len(ls) == len(lines):
    it = iter(lines)
    src = re.sub(r'^#line \d+', lambda m: '#line %d' % next(it), src, flags=re.M)
if size:
    src = re.sub(r'(sub_0000000140A808C0\(g_\w+, )\d+\)', lambda m: m.group(1) + str(size) + ')', src)
open(f, 'w').write(src)
print(va, 'size', size, 'lines', lines, 'path', bool(path), 'proto', proto.group(1) if proto else None)
