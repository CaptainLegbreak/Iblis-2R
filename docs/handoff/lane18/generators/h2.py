from atom import *
import itertools
v='140B86180'
s=open(f'{W}{v}/a0.cpp').read()
s=s.replace("    unsigned int aFields[3];                // 0x18\n","    unsigned int nId;                       // 0x18\n    unsigned int nKind;                     // 0x1C\n    unsigned int nLimit;                    // 0x20\n")
O="pVtbl(g_00000001416DE220), nCachedSize(0)\n    {\n        memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(aFields, 0, sizeof(aFields));\n    }"
assert O in s
C1=[("p","pVtbl(g_00000001416DE220), nCachedSize(0), nId(0), nKind(0), nLimit(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }"),
("m","pVtbl(g_00000001416DE220)\n    {\n        memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(&nCachedSize, 0, 16);\n    }"),
("q","pVtbl(g_00000001416DE220), nCachedSize(0)\n    {\n        memset(&nHasBits, 0, sizeof(nHasBits));\n        memset(&nId, 0, 12);\n    }")]
B="pManager->pSession->tStore.sub_0000000140BCCCE0(pManager->tHolder.Get(), &tInfo);"
C2=[("0",B),("1","Session_140B86180* pSession = pManager->pSession;\n        pSession->tStore.sub_0000000140BCCCE0(pManager->tHolder.Get(), &tInfo);"),
("2","Store_140B86180* pStore = &pManager->pSession->tStore;\n        pStore->sub_0000000140BCCCE0(pManager->tHolder.Get(), &tInfo);")]
I="bLocal(1) { aBuffer[0] = 0; }"
C3=[("a",I),("b","bLocal(1) { pData[0] = 0; }"),("c","bLocal(1) { *pData = 0; }")]
M="        Message_140B86180 tRequest;\n        "
for (a,x),(b,y),(c,z) in itertools.product(C1,C2,C3):
    t=s.replace(O,x).replace(I,z)
    w(v,f'b{a}{b}{c}',t.replace(B,y))
    if b!='0': w(v,f'c{a}{b}{c}',t.replace(M+B,"        "+y.split(";\n")[0]+";\n"+M+y.split(";\n        ")[1]))
