from atom import *
import re,itertools
ct={'z':"nHasBits(0), nCachedSize(0) {}",
'm':"nCachedSize(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }",
'n':"{ nCachedSize = 0; memset(&nHasBits, 0, sizeof(nHasBits)); }",
'k':"{ memset(&nHasBits, 0, 8); }",
'y':"{ nHasBits = 0; nCachedSize = 0; }"}
for v in('140C02AF0','140C02D80','140C02C50'):
    for a in '01':
        s=open(f'{W}{v}/a{a}.cpp').read()
        s=s.replace("bool sub_0000000140C02C50(unsigned int nId","bool sub_0000000140C02C50(unsigned long long nId").replace("tRequest.set_nId(nId)","tRequest.set_nId((unsigned int)nId)")
        s='#include <string.h>\n'+s
        for k,c in ct.items():
            t=re.sub(r"(Message_\w+\(\) : pVtbl\(g_\w+\)), nHasBits\(0\), nCachedSize\(0\) \{\}",lambda m:m[1]+(", " if c[0]=='n' else " ")+c,s); assert t!=s or k=='z'
            for q,r in(('0',"== 1"),('1',"- 1 == 0")):
                w(v,f'b{a}{k}{q}',t.replace("nState.load() == 1",f"nState.load() {r}"))
