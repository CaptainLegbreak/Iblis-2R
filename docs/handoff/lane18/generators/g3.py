from atom import *
import itertools
v='140B881A0'
s=open(f'{W}{v}/b0m0.cpp').read()
i=s.index("    Message_140B881A0 tRequest;")
h=s[:i]
M="    Message_140B881A0 tRequest;\n"
A="    tRequest.set_nId((unsigned int)nId);\n"; B="    tRequest.set_nKind(pService->nRegion);\n"; L="    tRequest.set_nLimit(100);\n"
G="    Guard_140BC8ED0 tGuard(1);\n"
call=lambda g:f"    return sub_0000000140BCA5B0(pService->tStore, (const Request_140BCA5B0*)&tRequest, pName, {g}, false) == 2;\n}}\n"
n=0
seqs=[M+A+B+L+G,M+A+B+G+L,M+A+G+B+L,M+G+A+B+L,G+M+A+B+L,M+G+B+A+L,M+B+A+L+G,M+B+L+A+G]
for q in seqs: w(v,f'c{n}',h+q+call("&tGuard")); n+=1
h2=h.replace("Guard_140BC8ED0(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}","Guard_140BC8ED0(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}\n    Guard_140BC8ED0* Self() { return this; }")
for q in (M+A+B+L,M+B+A+L): w(v,f'c{n}',h2+q+call("Guard_140BC8ED0(1).Self()")); n+=1
h3=h.replace("nKind(nLockKind), nMode(2), bDirty(false) {}","nMode(2), bDirty(false) { nKind = nLockKind; }")
w(v,f'c{n}',h3+seqs[0]+call("&tGuard")); n+=1
