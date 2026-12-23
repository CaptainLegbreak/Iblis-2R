from atom import *
import re
v='140C0DE20'
for b in('QAPG','SQAPG'):
    s=open(f'{W}{v}/a{b}.cpp').read()
    s=s.replace("    unsigned int nId;                       // 0x18\n    unsigned int nKind;                     // 0x1C\n    unsigned int nLimit;                    // 0x20\n","    unsigned int aFields[3];                // 0x18  the id, the kind and the limit\n")
    s=s.replace("nCachedSize(0), nId(0), nKind(0), nLimit(0) {","nCachedSize(0) {").replace("*pResult = tResponse.nId","*pResult = tResponse.aFields[0]")
    M="{ pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }"
    assert M in s
    for x,m in enumerate((M,M[:-1]+"memset(aFields, 0, sizeof(aFields)); }",M[:-1]+"aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; }",M[:2]+"aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; "+M[2:],M[:-1]+"memset(&nCachedSize, 0, 16); }")):
        t=s.replace(M,m)
        w(v,f'b{b}{x}',t)
        w(v,f'n{b}{x}',t.replace("    bool sub_0000000140C466A0(","    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n    __declspec(noalias) bool sub_0000000140C466A0("))
