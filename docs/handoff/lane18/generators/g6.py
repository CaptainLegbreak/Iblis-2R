from atom import *
import re
v='140C02D80'
for b in('ftMRABL','ftPMRABL','ftRMABL','c9','ftMRPABL'):
    s=open(f'{W}{v}/{b}.cpp').read()
    base=dict(o=s)
    base['v']=re.sub(r"\n    const void\* pVtbl;.*",lambda m:m[0],s)
    # register width: nId kept 64 bits / int
    base['i']=s.replace("unsigned long long nId, Text","unsigned int nId, Text")
    # fields as bits set after
    base['h']=re.sub(r"\{ nHasBits \|= (\d); (\w+) = n; \}",r"{ \2 = n; nHasBits |= \1; }",s)
    base['c']=s.replace("pVtbl(g_00000001417CBF80), nCachedSize(0) {","{ pVtbl = g_00000001417CBF80; nCachedSize = 0;")
    base['w']=s.replace("pVtbl(g_00000001417CBF80), nCachedSize(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }","{ nCachedSize = 0; memset(&nHasBits, 0, sizeof(nHasBits)); pVtbl = g_00000001417CBF80; }")
    base['q']=s.replace("nMode(2), bDirty(false) {}","nMode(2) { bDirty = false; }")
    for k,t in base.items(): w(v,f'h{k}{b}',t)
