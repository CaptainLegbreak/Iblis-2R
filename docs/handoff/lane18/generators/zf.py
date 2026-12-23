from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1404665B0'; s=open(f'{W}{v}/a0.cpp').read()
s=rep(s,"{ return pUnit ? pUnit->dwOwnerGUID : -1; }","\n{\n    int nId = -1;\n    if (pUnit)\n        nId = pUnit->dwOwnerGUID;\n    return nId;\n}")
s=rep(s,"(void* pUnit, int nSkill, unsigned char nLevel, unsigned char nFlag, int nUnused);   // 0x000000014028FEF0\n","(void* pUnit, int nSkill, int nLevel, int nFlag, int nUnused);   // 0x000000014028FEF0\n// iblis: differs the level is passed on as the whole number here\n")
G="""    if (!pPath)
        return nullptr;
    return pPath->pTarget != pUnit ? pPath->pTarget : nullptr;
"""
GV=["""    D2UnitStrc* pTarget = nullptr;
    if (pPath)
    {
        D2UnitStrc* pUsed = pPath->pTarget;
        pTarget = pUsed != pUnit ? pUsed : pTarget;
    }
    return pTarget;
""","""    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTarget;
    if (pTarget == pUnit)
        pTarget = nullptr;
    return pTarget;
""","""    D2UnitStrc* pTarget = nullptr;
    if (pPath && pPath->pTarget != pUnit)
        pTarget = pPath->pTarget;
    return pTarget;
"""]
X="            SetTargetId(pUnit, pTarget->id);\n            SetTargetType(pUnit, pTarget->dwUnitType);\n"
XV=[X,"            const int nTargetId = pTarget->id;\n            SetTargetId(pUnit, nTargetId);\n            const int nTargetType = pTarget->dwUnitType;\n            SetTargetType(pUnit, nTargetType);\n","            SetTarget(pUnit, pTarget);\n"]
ST='''inline void SetTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (pTarget->id != -1 && pUnit->dwUnitType == 0 && pUnit->pData)
        ((PlayerData_1404665B0*)pUnit->pData)->nTargetId = pTarget->id;
    const int nType = pTarget->dwUnitType;
    if (pUnit->dwUnitType == 0 && pUnit->pData)
        ((PlayerData_1404665B0*)pUnit->pData)->nTargetType = nType;
}

'''
n=0
for g,x in itertools.product(GV,XV):
    t=rep(rep(s,G,g),X,x)
    if x==XV[2]: t=t.replace("// Makes the skill's pet",ST+"// Makes the skill's pet")
    w(v,f'b{n}',t); n+=1
