#!/usr/bin/env python3
# ip2 VA hex...: decode a compressed ip2state map into offsets
import sys
b=bytes.fromhex(sys.argv[1]); p=0
def u():
    global p
    x=b[p]
    n=[1,2,1,3,1,2,1,4,1,2,1,3,1,2,1,5][x&15]
    v=int.from_bytes(b[p:p+n],'little')
    p+=n
    if n<5: return v>>n if n<4 else v>>4
    return int.from_bytes(b[p-4:p],'little')
n=u(); ip=0; out=[]
for i in range(n):
    if p>=len(b): break
    ip+=u(); s=u()-1 if p<len(b) else None; out.append('%x:%s'%(ip,s))
print(n,out)
