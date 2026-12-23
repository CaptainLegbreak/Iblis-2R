from atom import *
import itertools
v='140C02AF0'
s=open(f'{W}{v}/ib0m0.cpp').read()
s=s.replace("Guard_140C44300(unsigned int nLockKind) :","Guard_140C44300* Self() { return this; }\n    Guard_140C44300(unsigned int nLockKind) :")
i=s.index("    Message_140C02AF0 tRequest;"); h=s[:i]
S={'A':"tRequest.set_nId((unsigned int)nId);",'B':"tRequest.set_nKind(nRegion);",'L':"tRequest.set_nLimit(100);",'M':"Message_140C02AF0 tRequest;",'R':"const unsigned int nRegion = pSession->nRegion;"}
for q in('MRABL','RMABL','MRBAL','MARBL','MABRL'):
    for g,gd,a in(('t','','Guard_140C44300(0).Self()'),('g','    Guard_140C44300 tGuard(0);\n','&tGuard')):
        w(v,f'f{g}{q}',h+''.join("    "+S[x]+"\n" for x in q)+gd+f"    return pSession->tStore.sub_0000000140C45CE0((const Request_140C45CE0*)&tRequest, pName, {a});\n}}\n")
