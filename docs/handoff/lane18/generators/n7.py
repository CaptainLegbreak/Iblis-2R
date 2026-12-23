from atom import w,W
import re,itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1411201C0'; s=open(f'{W}{v}/c0.cpp').read()
s=rep(s,'void sub_0000000140900760(void* pObject);','struct Map_140900760;\nvoid sub_0000000140900760(Map_140900760* pMap);').replace('sub_0000000140900760(this);','sub_0000000140900760((Map_140900760*)this);')
w(v,'f0',s)
exec(open('/home/claude/gen/inv.py').read().split("if __name__")[0])
A=open('/home/claude/iblis-2r/queue/attempted/1412849F0/best.cpp').read()
va='1412849F0'
cls=A[A.index('extern const char g_00000001417D4090[];'):A.index('struct Request_')]
C0=A[A.index('    Message_1411CB960()\n'):A.index('    ~Message_1411CB960()\n')]
def ctor(order,d): 
    L={'h':'        aHasBits[0] = 0;\n        nCachedSize = 0;\n','s':''.join(f'        pString{x} = {"pEmpty" if d else "g_0000000141DEAF58"};\n' for x in (40,58,60,68,70)),'3':'        p38 = nullptr;\n','1':'        p18 = nullptr;\n','b':'        b78 = false;\n'}
    return '    Message_1411CB960()\n    {\n        sub_0000000140713320();\n'+('        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;\n' if d else '')+''.join(L[c] for c in order)+'    }\n'
j=B.index('struct Service_141284DD0')
pre='''// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
#include "D2R/Allocator.h"
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
'''
n=0
for d in (0,1):
  for o in ('hs31b','hs13b','h3s1b','sh31b','hs3b1','31hsb','h31sb','3h1sb'):
    s=pre+cls.replace(C0,ctor(o,d))+B[j:].replace('Reply_141284DD0','Message_1411CB960').replace('141284DD0',va)
    w(va,f'a{n:02d}',s); n+=1
