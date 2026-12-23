from atom import *
import re
v='140C02AF0'
for b in('b0m0','b1m0'):
    s=open(f'{W}{v}/{b}.cpp').read()
    s=re.sub(r"    unsigned int nId; .*\n    unsigned int nKind; .*\n    unsigned int nLimit; .*\n","    unsigned int aFields[3];                // 0x18  the id, the kind and the limit\n",s)
    for i,n in enumerate(('nId','nKind','nLimit')): s=s.replace(f" {n} = n; }}",f" aFields[{i}] = n; }}")
    w(v,'i'+b,s)
    w(v,'j'+b,s.replace("nHasBits(0)","nHasBits(0)").replace("unsigned int nHasBits;  ","unsigned int aHasBits[1];").replace("nHasBits","aHasBits[0]").replace("aaHas","aHas"))
