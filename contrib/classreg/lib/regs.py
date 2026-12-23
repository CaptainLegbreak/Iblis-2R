import sys; _w=sys.argv[1:]; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
def seq(c):
    r=[]
    for i,x in enumerate(c):
        m=re.match(r'mov rdx, (r\w+)$',x)
        if m and any(y.startswith('call F') for y in c[i+1:i+3]): r.append(m.group(1))
    return ' '.join(r)
if _w:
    V=int(_w[0],16)
    print(seq(mass.orig(V)))
    for f in _w[1:]: print(seq(mass.code(V,[open('work/%s/%s.cpp'%(_w[0],f)).read()])[0]))
