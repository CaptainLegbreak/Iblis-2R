from atom import *
import itertools
v='140B881A0'
s=open(f'{W}{v}/c9.cpp').read()
i=s.index("    Message_140B881A0 tRequest;")
h=s[:i]; k=h.index("struct Service_140B881A0")
hh=h.replace("Guard_140BC8ED0* Self() { return this; }","")
S={'A':"tRequest.set_nId((unsigned int)nId);",'B':"tRequest.set_nKind(pService->nRegion);",'L':"tRequest.set_nLimit(100);"}
n=0
M="    Message_140B881A0 tRequest;\n"
C="    return sub_0000000140BCA5B0(pService->tStore, (const Request_140BCA5B0*)&tRequest, pName, Guard_140BC8ED0(1).Self(), false) == 2;\n}\n"
for p in itertools.permutations('ABL'):
    w(v,f'd{"".join(p)}',h+M+''.join("    "+S[x]+"\n" for x in p)+C)
# guard's holder by wrapper that takes the lock by reference
pre="// Looks an entry up; the guard lives for the call.\ninline int Find_140B881A0(void* pStore, const Request_140BCA5B0* pRequest, Text_140BCA5B0* pName, const Guard_140BC8ED0& tGuard, bool bArg)\n{\n    return sub_0000000140BCA5B0(pStore, pRequest, pName, const_cast<Guard_140BC8ED0*>(&tGuard), bArg);\n}\n"
h5=hh[:k]+pre+hh[k:]
for p in itertools.permutations('ABL'):
    w(v,f'e{"".join(p)}',h5+M+''.join("    "+S[x]+"\n" for x in p)+"    return Find_140B881A0(pService->tStore, (const Request_140BCA5B0*)&tRequest, pName, Guard_140BC8ED0(1), false) == 2;\n}\n")
