from atom import *
from l1 import build,v
Z0=": nCachedSize(0) { pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }"
Z1=": nCachedSize(0) { pVtbl = g_00000001417CBF80; %s memset(&nHasBits, 0, sizeof(nHasBits)); }"
SE="tKey.set_nId(nId);\n        tKey.set_nLimit(100);\n        tKey.set_nKind(0x4F5349);"
NA="// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.\n__declspec(noalias) "
for ka in(0,1):
    fz="aFields[0] = 0; aFields[1] = 0; aFields[2] = 0;" if ka else "nId = 0; nKind = 0; nLimit = 0;"
    for z,ZZ in enumerate((Z0,Z1%fz)):
        for o in('KABLCG','KBALCG','CKABLG'):
            s=build(ka,ZZ,SE,1,o)
            s=s.replace("bool sub_0000000140C44300(",NA+"bool sub_0000000140C44300(",1).replace("bool sub_0000000140C4AEA0(",NA+"bool sub_0000000140C4AEA0(",1)
            s=s.replace("__forceinline Account_140C0E780() : nCachedSize(0) {","__forceinline Account_140C0E780() : nCachedSize(0), nId(0) {")
            s=s.replace("AccountStorage_140C0E780* pThis, unsigned int nId,","AccountStorage_140C0E780* pThis, unsigned long long nId,").replace("tKey.set_nId(nId);\n        tKey.set_nKind(pThis","tKey.set_nId((unsigned int)nId);\n        tKey.set_nKind(pThis").replace("GetAccount(nId,","GetAccount((unsigned int)nId,").replace("        tKey.set_nId(nId);\n        tKey.set_nLimit(100);\n        Acc","        tKey.set_nId((unsigned int)nId);\n        tKey.set_nLimit(100);\n        Acc")
            w(v,f'b{ka}{z}{o}',s)
