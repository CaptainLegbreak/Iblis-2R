from atom import w,W
import re,itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='14109BA90'; s=open(f'{W}{v}/c0.cpp').read()
s=rep(s,'void sub_000000014088F1C0(void* pObject);','struct Map_14088F1C0;\nvoid sub_000000014088F1C0(Map_14088F1C0* pMap);').replace('sub_000000014088F1C0(this);','sub_000000014088F1C0((Map_14088F1C0*)this);')
w(v,'f0',s)
exec(open('/home/claude/gen/inv.py').read().split("if __name__")[0])
A=open('/home/claude/iblis-2r/queue/attempted/1411FFEA0/best.cpp').read()
va='1411FFEA0'
cls=A[A.index('extern const char g_00000001416E6B38[];'):A.index('struct Request_')]
C0=A[A.index('    Message_141147200()\n'):A.index('    ~Message_141147200()\n')]
def ctor(order,d): 
    L={'h':'        aHasBits[0] = 0;\n        nCachedSize = 0;\n','s':''.join(f'        pString{x} = {"pEmpty" if d else "g_0000000141CFBD30"};\n' for x in (40,58,60,68,70)),'3':'        p38 = nullptr;\n','1':'        p18 = nullptr;\n','b':'        b78 = false;\n'}
    return '    Message_141147200()\n    {\n        sub_00000001406A3620();\n'+('        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;\n' if d else '')+''.join(L[c] for c in order)+'    }\n'
j=B.index('struct Service_141200280')
pre='''// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
#include "D2R/Allocator.h"
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
struct ProtoString_14132B2C0;
ProtoString_14132B2C0* sub_00000001406A3620();   // 0x00000001406A3620
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
'''
n=0
for d in (0,1):
  for o in ('hs31b','hs13b','h3s1b','sh31b','hs3b1','31hsb','h31sb','3h1sb'):
    s=pre+cls.replace(C0,ctor(o,d))+B[j:].replace('Reply_141200280','Message_141147200').replace('141200280',va)
    w(va,f'a{n:02d}',s); n+=1
