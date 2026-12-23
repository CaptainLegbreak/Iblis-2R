from atom import *
import re
v='140C02AF0'
s=open(f'{W}{v}/ftMARBL.cpp').read()
n=0
def o(t):
    global n
    assert t!=s; w(v,f'y{n}',t); print(n,end=' '); n+=1
o(s.replace("unsigned int nHasBits;  ","unsigned int aHasBits[1];").replace("nHasBits","aHasBits[0]").replace("aaHas","aHas"))
o(s.replace("bool sub_0000000140C02AF0(unsigned long long nId","bool sub_0000000140C02AF0(void* nId").replace("(unsigned int)nId","(unsigned int)(unsigned long long)nId"))
o(s.replace("bool sub_0000000140C02AF0(unsigned long long nId","struct Id_140C02AF0 { unsigned int nLow; unsigned int nHigh; };\nbool sub_0000000140C02AF0(Id_140C02AF0 nId").replace("(unsigned int)nId","nId.nLow"))
o(s.replace("    unsigned int aFields[3]; ","    int aFields[3]; "))
o(re.sub(r"    unsigned int aFields\[3\];.*","    union\n    {\n        unsigned int aFields[3];                // 0x18  the id, the kind and the limit\n        unsigned char aRaw[12];\n    };",s))
o(re.sub(r"    unsigned int aFields\[3\];.*","    unsigned int nId;                       // 0x18\n    unsigned int aFields[2];",s).replace("aFields[0] = n","nId = n").replace("aFields[1] = n","aFields[0] = n").replace("aFields[2] = n","aFields[1] = n"))
o(s.replace("const unsigned int nRegion","unsigned int nRegion"))
o(s.replace("nState.load()","nState.load(std::memory_order_acquire)"))
o(s.replace("nState.load()","nState.load(std::memory_order_relaxed)"))
o(s.replace("pSession->nState.load() == 1","pSession->nState == 1"))
o(s.replace("Manager_140C02AF0* pManager = (Manager_140C02AF0*)sub_0000000140C062C0();","Manager_140C02AF0& tManager = *(Manager_140C02AF0*)sub_0000000140C062C0();").replace("pManager->","tManager."))
o(s.replace("    if (!pManager->IsReady())\n        return false;\n","    if (pManager->IsReady())\n    {\n").replace("Guard_140C44300(0).Self());\n}","Guard_140C44300(0).Self());\n    }\n    return false;\n}"))
o(s.replace("    return pSession->tStore","    const bool bFound = pSession->tStore").replace("Guard_140C44300(0).Self());\n}","Guard_140C44300(0).Self());\n    return bFound;\n}"))
o(s.replace("std::atomic<int>","std::atomic<unsigned int>"))
o("// iblis: std:c++17\n"+s)
