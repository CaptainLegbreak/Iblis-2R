import sys; V=int(sys.argv[1],16); F=sys.argv[2:]; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
import collections
O=mass.orig(V)
def sig(c): return len(c),sum(x.startswith('call') for x in c),[i for i,x in enumerate(c) if x.startswith('call F')][-9:]
print('orig',sig(O))
for f in F: c=mass.code(V,[open('work/%X/%s.cpp'%(V,f)).read()])[0]; print(f,sig(c),mass.diff(O,c))
