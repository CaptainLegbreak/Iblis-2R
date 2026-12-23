from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1402C1170/b01.cpp').read()
a=s.index("inline int GetLevel_1402C1170"); b=s.index("// A skill formula's"); 
B='''inline int GetLevel_1402C1170(Game_140291B00* pUnit, Entry_140291B00* pSkill)
{
    int nResult = 0;
    if (pSkill)
    {
        int nLevel = pSkill->nLevel;
        if (pSkill->nIndex == -1)
            nLevel += sub_0000000140292180(pUnit, pSkill, 0);
        const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
        CLAMP
    }
    return nResult;
}

'''
CL=["if (nLevel > 0)\n            nResult = nLevel;\n        if (nResult >= *pMax)\n            nResult = *pMax;","nResult = nLevel > 0 ? nLevel : 0;\n        if (nResult >= *pMax)\n            nResult = *pMax;","nResult = nLevel > 0 ? nLevel : 0;\n        nResult = nResult < *pMax ? nResult : *pMax;"]
f0=s[s.index("// The unit's own copy"):a]
# whole thing inline in the body
def full(cl):
    return s[:s.index("// The unit's own copy")]+s[b:s.index("    Game_140291B00* pUnit = pContext->pUnit;")]+'''    Game_140291B00* pUnit = pContext->pUnit;
    int nResult = 0;
    if (pUnit && pUnit->pSkills)
    {
        // the unit's own copy of the skill: the one that came from no item, else the one of the highest level
        Entry_140291B00* pBest = nullptr;
        for (Entry_140291B00* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
        {
            if (pSkill->pRecord->nSkillId != nSkillId || pSkill->n4C != 0)
                continue;
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nIndex == -1)
                pBest = pSkill;
            else if (pBest->nIndex != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
        if (pBest)
        {
            int nLevel = pBest->nLevel;
            if (pBest->nIndex == -1)
                nLevel += sub_0000000140292180(pUnit, pBest, 0);
            const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
            '''+cl.replace("\n","\n    ")+'''
        }
    }
    return sub_000000014028DCD0(nVersion, pUnit, (unsigned char)nFlag, nSkillId, nResult);
}
'''
for n,c in enumerate(CL): w('1402C1170',f'c{n}',s[:a]+B.replace("CLAMP",c)+s[b:]); w('1402C1170',f'd{n}',full(c))
s=open(W+'140329C40/a0.cpp').read()
G=s[s.index("inline ItemData_140329C40* GetItemData"):s.index("// Rolls the item")]
G2='''inline int* GetSeed(Unit* pItem)
{
    if (pItem && pItem->dwType == 4 && pItem->pItemData)
        return &pItem->pItemData->nFirst;
    return nullptr;
}
inline void SetQuality(Unit* pItem, int nQuality)
{
    if (pItem && pItem->dwType == 4 && pItem->pItemData)
        pItem->pItemData->nQuality = nQuality;
}

'''
s=rep(s,G,G2)
X="    Unit* pItem = *ppItem;\n    D2_ASSERT(pItem);\n    D2_ASSERT(pItem->dwType == 4);\n    D2_ASSERT(pItem->pItemData);\n    pItem->pItemData->nFileIndex = nSeed;\n"
Y="    SetFileIndex(*ppItem, nSeed);\n"
s2=rep(s,X,Y).replace("    pItem = *ppItem;\n","    Unit* pItem = *ppItem;\n").replace("// Rolls the item","inline void SetFileIndex(Unit* pItem, unsigned int nFileIndex)\n{\n    D2_ASSERT(pItem);\n    D2_ASSERT(pItem->dwType == 4);\n    ItemData_140329C40* pData = pItem->pItemData;\n    D2_ASSERT(pData);\n    pData->nFileIndex = nFileIndex;\n}\n\n// Rolls the item")
w('140329C40','b0',s); w('140329C40','b1',s2)
w('140329C40','b2',s2.replace("    int* pItemSeed = GetSeed(*ppItem);\n    pItemSeed[0] = nSeed;\n    pItemSeed[1] = 666;","    InitSeed(GetSeed(*ppItem), nSeed);").replace("inline void SetQuality","inline void InitSeed(int* pSeed, int nSeed)\n{\n    pSeed[0] = nSeed;\n    pSeed[1] = 666;\n}\ninline void SetQuality"))
