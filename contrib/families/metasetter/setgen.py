# setgen.py VA: read the brief, pick try_cast, member offset/type, run setter.py
import re,sys,subprocess
va=sys.argv[1]
L=[l[18:].split(';')[0].strip() for l in open(f'work/{va}/BRIEF.md') if re.match(r'^00000001[0-9A-F]{8}  ',l)]
calls=[re.search(r'call 0x([0-9a-f]+)',l).group(1) for l in L if re.match(r'call 0x1',l)]
tc=calls[0]
# the store after the call to 0x140548ce0
i=next(k for k,l in enumerate(L) if l.startswith('call 0x'+calls[2]))
load,store=L[i+1],L[i+2]
seq=L[i+1:i+5]
if seq[0].startswith('movsd xmm0, qword ptr [rax]') and seq[1].startswith('mov ecx, dword ptr [rax + 8]') and seq[2].startswith('movsd qword ptr [rsi'):
    load='VALUE12'; store=seq[2]
elif seq[0].startswith('movss xmm0, dword ptr [rax]') and seq[1].startswith('movss xmm1, dword ptr [rax + 4]') and seq[2].startswith('movss dword ptr [rsi'):
    load='VEC2F'; store=seq[2]
m=re.search(r'\[r\w+ \+ (0x[0-9a-f]+|\d+)\]|\[r\w+\]',store)
off=hex(int(m.group(1),0)) if m and m.group(1) else '0x0'
w={'byte':'unsigned char','word':'short','dword':'int','qword':'long long'}
if load=='VALUE12': t='Value12'
elif load=='VEC2F': t='Vector2'
elif load.startswith('movss'): t='float'
elif load.startswith('movsd'): t='double'
elif load.startswith('movups') or load.startswith('movdqu'): t='Value16'
else:
    k=re.search(r'(byte|word|dword|qword) ptr',load+' '+store).group(1); t=w[k]
if t is None:
    print(va,'UNHANDLED',load,'|',store); sys.exit(1)
import json
r=json.load(open('build/registry.json'))['functions'].get('0x%016X'%int(tc,16))
anyt='Any_1405A46B0'
if r:
    mm=re.search(r'\((\w+) const\*\)',r['proto'])
    if mm: anyt=mm.group(1)
def ptype(a, default):
    e=json.load(open('build/registry.json'))['functions'].get('0x%016X'%int(a,16))
    if not e: return default
    mm=re.search(r'\((\w+)(?: const)?\*\)',e['proto'])
    return mm.group(1) if mm else default
subprocess.run(['python3',__import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)),'setter.py'),va,tc,off,t,anyt,calls[1],ptype(calls[1],'MetaAny_140548580'),calls[2],ptype(calls[2],'Any_140548CE0')])
print(va,tc,off,t,'|',load,'|',store)
