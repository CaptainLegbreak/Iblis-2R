import re,sys
v=sys.argv[1].upper().replace('0X','').lstrip('0'); s=open('work/%s/candidate.cpp'%v).read()
s=re.sub(r'//[^\n]*|/\*.*?\*/','',s,flags=re.S if 0 else 0)
bad=[w for w in ('_ReadWriteBarrier();','_ReadWriteBarrier ();','_WriteBarrier();','_ReadBarrier();','atomic_signal_fence','__restrict','naked','#pragma optimize','__asm') if w in s]
k=re.sub(r'long volatile\s*\*|volatile long\s*\*|(long volatile|volatile long|unsigned int volatile|volatile unsigned int) n(Uses|Weaks|Refs|RefCount|State|Version)\b','',s) if '_Interlocked' in s else s
if re.search(r'\bvolatile\b',k): bad.append('volatile (look at it; docs say when)')
if bad: print(v,'NOT SUBMITTED: refused trick:',bad); sys.exit(1)
