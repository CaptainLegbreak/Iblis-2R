import json,re,sys
d=json.load(open('/home/claude/judged.json'))
for e in sorted(d,key=lambda x:int(x,16)):
    if not {f[0] for f in d[e]['flags']}&{'volatile','atomic'}: continue
    out=[]
    for n,l in enumerate(open('/tmp/boardrepo/queue/submitted/%s/candidate.cpp'%e,errors='replace').read().split('\n'),1):
        c=l.split('//')[0]
        if not re.search(r'\bvolatile\b|atomic|__iso_volatile',c): continue
        if re.match(r'\s*(extern "C"|#)',c): continue
        if re.search(r'volatile\s+(long|int)\s+(nUses|nWeaks|nRefs|nWeakRefs|nRefCount|nWeakCount)\b|(long|int)\s+volatile\s+(nUses|nWeaks|nRefs|nWeakRefs|nRefCount|nUses, nWeaks)\b|atomic<(long|int|unsigned int|unsigned long)>\s+(nUses|nWeaks|nRefs|nWeakRefs|nRefCount)\b',c): continue
        if re.search(r'_Interlocked\w+\(\s*(?:\(|reinterpret_cast<)',c): continue
        if re.search(r'__iso_volatile_load32\(reinterpret_cast<(const )?volatile int\*>\(&(this->)?(\w+->)?(nUses|_Uses|nRefs)\)',c): continue
        out.append('  %d: %s'%(n,l.strip()[:210]))
    print('##',e); print('\n'.join(out))
