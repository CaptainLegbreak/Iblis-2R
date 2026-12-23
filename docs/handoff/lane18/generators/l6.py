from atom import *
v='140C0E780'
s=open(f'{W}{v}/hb00KABLCG000.cpp').read()
f=open(f'{W}{v}/fb00KABLCG.cpp').read()
def flat(s,K):
    a=s.index("        if (pThis->pSession->tStore.GetAccount("); b=s.index("            tGuard.Unlock();",a)
    e=s.index("    }\n    return bFound;",b)
    inner=s[b:e].rstrip()
    assert inner.endswith("}"); inner=inner[:-1].rstrip()
    S=f"        Store_140C0E780* pStore = &pThis->pSession->tStore;\n"
    G="        sub_0000000140C44300(&tGuard, (Lock_140C44300*)pStore);\n        long long nIndex;\n"
    KB="""        bool bKnown;
        {
            Key_140C0E780 tLookup;
            tLookup.set_nId((unsigned int)nId);
            tLookup.set_nLimit(100);
            tLookup.set_nKind(0x4F5349);
            bKnown = sub_0000000140C4AEA0((Owner_140C46460*)pStore, (Key_140C46460*)&tLookup, &nIndex, nullptr, &tGuard);
        }
"""
    if K==0:
        T="        if (bKnown && pStore->pEntries[nIndex].bValid && pStore->pEntries[nIndex].bHasAccount)\n        {\n            tAccount.set_nId(pStore->pEntries[nIndex].nAccount);\n"+inner+"\n        }\n"
        return s[:a]+S+G+KB+T+s[e:]
    if K==1:
        # found flag from the inner block, then the result block
        T="        bool bGot = false;\n        if (bKnown)\n        {\n            const Entry_140C0E780* pEntry = &pStore->pEntries[nIndex];\n            if (pEntry->bValid && pEntry->bHasAccount)\n            {\n                tAccount.set_nId(pEntry->nAccount);\n                bGot = true;\n            }\n        }\n        if (bGot)\n        {\n"+inner+"\n        }\n"
        return s[:a]+S+G+KB+T+s[e:]
for n,x in (('s',s),('f',f)):
    for k in(0,1): w(v,f'j{n}{k}',flat(x,k))
