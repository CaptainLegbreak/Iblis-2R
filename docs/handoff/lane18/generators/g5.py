from atom import *
import itertools
v='140C02D80'
s=open(f'{W}{v}/c9.cpp').read()
i=s.index("    Message_140C02D80 tRequest;"); h=s[:i]
S={'A':"tRequest.set_nId((unsigned int)nId);",'B':"tRequest.set_nKind(nRegion);",'L':"tRequest.set_nLimit(100);",'M':"Message_140C02D80 tRequest;",'R':"const unsigned int nRegion = pService->nRegion;",'P':"char* pStore = pService->tStore;"}
for q in('RMABL','RMBAL','MRABL','PRMABL','PMRABL','RPMABL','RPMBAL','PRMBAL','MRPABL'):
    st='pStore' if 'P' in q else 'pService->tStore'
    for g,gd,a in(('t','','Guard_140C44300(1).Self()'),('g','    Guard_140C44300 tGuard(1);\n','&tGuard')):
        w(v,f'f{g}{q}',h+''.join("    "+S[x]+"\n" for x in q)+gd+f"    return sub_0000000140C459E0({st}, (const Request_140C459E0*)&tRequest, pName, {a}, false) == 2;\n}}\n")
