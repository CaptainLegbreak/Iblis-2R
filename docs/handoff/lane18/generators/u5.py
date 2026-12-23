from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1402C1170/a0.cpp').read()
a=s.index("    int nLevel = GetLevel_1402C1170(pContext"); 
s=s[:a]+'''    Game_140291B00* pUnit = pContext->pUnit;
    int nLevel = GetLevel_1402C1170(pUnit, FindSkill_1402C1170(pUnit, nSkillId));
    return sub_000000014028DCD0(nVersion, pUnit, (unsigned char)nFlag, nSkillId, nLevel);
}
'''
T=s[s.index("    int nLevel = pSkill->nLevel;"):s.index("// A skill formula's")]
A="    int nLevel = pSkill->nLevel;\n    if (pSkill->nIndex == -1)\n        nLevel += sub_0000000140292180(pUnit, pSkill, 0);\n"
TV=[A+"    const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;\n    int nResult = nLevel > 0 ? nLevel : 0;\n    if (nResult >= *pMax)\n        nResult = *pMax;\n    return nResult;\n}\n",
A+"    const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;\n    int nResult = nLevel > 0 ? nLevel : 0;\n    return nResult < *pMax ? nResult : *pMax;\n}\n",
A+"    const int& nMax = *DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;\n    return Min(Max(nLevel, 0), nMax);\n}\n",
A+"    const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;\n    int nResult = nLevel > 0 ? nLevel : 0;\n    if (nResult < *pMax)\n        return nResult;\n    return *pMax;\n}\n"]
MM="inline const int& Max(const int& a, const int& b) { return a < b ? b : a; }\ninline const int& Min(const int& a, const int& b) { return b < a ? b : a; }\n"
F0=s[s.index("    if (!pUnit || !pUnit->pSkills)"):s.index("    return pBest;")]
FV=[F0,F0.replace("    Entry_140291B00* pBest = nullptr;\n    for (Entry_140291B00* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)","    Entry_140291B00* pSkill = pUnit->pSkills->pFirst;\n    if (!pSkill)\n        return nullptr;\n    Entry_140291B00* pBest = nullptr;\n    for (; pSkill; pSkill = pSkill->pNext)")]
FV+=[x.replace('''            continue;
        if (!pBest)
            pBest = pSkill;
        else if (pSkill->nIndex == -1)
            pBest = pSkill;
        else if (pBest->nIndex != -1 && pSkill->nLevel > pBest->nLevel)
            pBest = pSkill;
''','''            continue;
        if (!pBest)
            pBest = pSkill;
        else if (pSkill->nIndex == -1)
            pBest = pSkill;
        else if (pBest->nIndex != -1)
            pBest = pSkill->nLevel > pBest->nLevel ? pSkill : pBest;
''') for x in FV]
n=0
for t,f in itertools.product(TV,FV):
    w('1402C1170',f'b{n:02d}',rep(rep(s,T,t+"\n"),F0,f).replace("int sub_0000000140292180(",MM+"int sub_0000000140292180(",1)); n+=1
