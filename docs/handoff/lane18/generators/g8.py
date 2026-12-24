from atom import *
import itertools
v='140B87F00'
s=open(f'{W}{v}/ib0m0.cpp').read()
s=s.replace("Guard_140BC8ED0(unsigned int nLockKind) :","Guard_140BC8ED0* Self() { return this; }\n    Guard_140BC8ED0(unsigned int nLockKind) :")
i=s.index("    Message_140B87F00 tRequest;"); h=s[:i]
S={'A':"tRequest.set_nId((unsigned int)nId);",'B':"tRequest.set_nKind(nRegion);",'L':"tRequest.set_nLimit(100);",'M':"Message_140B87F00 tRequest;",'R':"const unsigned int nRegion = pSession->nRegion;"}
for q in('MRABL','RMABL','MRBAL','MARBL','MABRL'):
    for g,gd,a in(('t','','Guard_140BC8ED0(0).Self()'),('g','    Guard_140BC8ED0 tGuard(0);\n','&tGuard')):
        w(v,f'f{g}{q}',h+''.join("    "+S[x]+"\n" for x in q)+gd+f"    return pSession->tStore.sub_0000000140BCA8B0((const Request_140BCA8B0*)&tRequest, pName, {a});\n}}\n")
