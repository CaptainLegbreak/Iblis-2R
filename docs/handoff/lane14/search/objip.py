#!/usr/bin/env python3
# objip VA name : ours ip2state of the target decoded, and the original's (by searching the bytes around)
import sys,struct,subprocess
d=open(f'/home/claude/iblis-2r/work/{sys.argv[1]}/candidate.obj','rb').read(); big=d[:4]==b'\0\0\xff\xff'
so,ns=struct.unpack_from('<II',d,48 if big else 8); W=20 if big else 18; st=so+ns*W; S=56 if big else 20; i=0
while i<ns:
    e=so+i*W; nm=d[e:e+8]
    if nm[:4]==b'\0\0\0\0': k=struct.unpack_from('<I',nm,4)[0]; name=d[st+k:d.index(b'\0',st+k)].decode()
    else: name=nm.rstrip(b'\0').decode('latin1')
    val=struct.unpack_from('<I',d,e+8)[0]; sec=struct.unpack_from('<i' if big else '<h',d,e+12)[0]
    if '$ip2state' in name and sys.argv[2] in name:
        h=S+(sec-1)*40; sz,po=struct.unpack_from('<II',d,h+16); print(d[po+val:po+val+48].hex())
    i+=1+d[e+W-1]
