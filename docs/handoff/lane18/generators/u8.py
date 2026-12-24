from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1402E0780/b0.cpp').read()
G=s[s.index("inline int* GetSeed"):s.index("inline void SetQuality")]
GV=[G,'''inline int* GetSeed(Unit* pItem)
{
    int* pSeed = nullptr;
    if (pItem && pItem->dwType == 4 && pItem->pItemData)
        pSeed = &pItem->pItemData->nFirst;
    return pSeed;
}
''','''inline int* GetSeed(Unit* pItem)
{
    if (!pItem || pItem->dwType != 4)
        return nullptr;
    ItemData_1402E0780* pData = pItem->pItemData;
    return pData ? &pData->nFirst : nullptr;
}
''','''inline int* GetSeed(Unit* pItem)
{
    if (!pItem || pItem->dwType != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->nFirst;
}
''']
S1="    int nSeed = *pSeed;\n"
I="    int* pItemSeed = GetSeed(*ppItem);\n    pItemSeed[0] = nSeed;\n    pItemSeed[1] = 666;\n"
E1="    pItem = *ppItem;\n    *pSeed = *GetSeed(pItem);\n    sub_000000014022EFB0(pItem);\n    sub_0000000140381B10(pItem, pSpec);\n"
for x in(S1,I,E1): assert x in s,x
IV=[I,"    InitSeed(GetSeed(*ppItem), nSeed);\n"]
EV=[E1,"    *pSeed = *GetSeed(*ppItem);\n    sub_000000014022EFB0(*ppItem);\n    sub_0000000140381B10(*ppItem, pSpec);\n","    Unit* pLast = *ppItem;\n    *pSeed = *GetSeed(pLast);\n    sub_000000014022EFB0(pLast);\n    sub_0000000140381B10(pLast, pSpec);\n"]
SV=[S1,"    const unsigned int nSeed = *(unsigned int*)pSeed;\n","    int nSeed;\n    nSeed = *pSeed;\n"]
n=0
for g,i,e,q in itertools.product(GV,IV,EV,range(2)):
    t=s.replace(G,g+"inline void InitSeed(int* pSeed, int nSeed)\n{\n    pSeed[0] = nSeed;\n    pSeed[1] = 666;\n}\n").replace(I,i).replace(E1,e)
    if q: t=t.replace(S1,"").replace("    pItem->pItemData->nFileIndex = nSeed;","    int nSeed = *pSeed;\n    pItem->pItemData->nFileIndex = nSeed;")
    w('1402E0780',f'c{n:02d}',t); n+=1
