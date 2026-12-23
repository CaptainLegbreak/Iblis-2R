from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1404665B0'; s=open(f'{W}{v}/b0.cpp').read()
A="inline int GetOwnerId(D2UnitStrc* pUnit) \n{\n    int nId = -1;\n    if (pUnit)\n        nId = pUnit->dwOwnerGUID;\n    return nId;\n}"; assert A in s
AV=[A,A.replace("int nId = -1","unsigned int nId = 0xFFFFFFFF"),A.replace("int GetOwnerId","unsigned int GetOwnerId").replace("int nId = -1","unsigned int nId = 0xFFFFFFFFu")]
i=s.index("    D2UnitStrc* pTarget = nullptr;\n    if (pPath)"); j=s.index("}\ninline void SetTargetId"); G=s[i:j]
GV=[G,"    D2UnitStrc* pTarget = nullptr;\n    if (!pPath)\n        return pTarget;\n    D2UnitStrc* const pUsed = pPath->pTarget;\n    if (pUsed != pUnit)\n        pTarget = pUsed;\n    return pTarget;\n","    return pPath ? (pPath->pTarget == pUnit ? nullptr : pPath->pTarget) : nullptr;\n"]
X="            SetTargetId(pUnit, pTarget->id);\n            SetTargetType(pUnit, pTarget->dwUnitType);\n"
XV=[X,"            const Key_VV tKey = { pTarget->dwUnitType, 0, pTarget->id };\n            SetTargetId(pUnit, tKey.nId);\n            SetTargetType(pUnit, tKey.nType);\n","            SetTargetId(pUnit, pTarget->id);\n            struct { int n; } tType = { pTarget->dwUnitType };\n            SetTargetType(pUnit, tType.n);\n","            SetTargetId(pUnit, pTarget->id);\n            SetTargetType2(pUnit, pTarget->dwUnitType);\n"]
S2='''inline void SetTargetType2(D2UnitStrc* pUnit, const int& rType)
{
    const int nType = rType;
    if (pUnit->dwUnitType != 0 || !pUnit->pData)
        return;
    ((PlayerData_1404665B0*)pUnit->pData)->nTargetType = nType;
}

'''
n=0
for a,g,x in itertools.product(AV,GV,XV):
    t=rep(rep(rep(s,A,a),G,g),X,x.replace("VV",v))
    t=t.replace("// Makes the skill's pet",(S2 if x==XV[3] else "")+("struct Key_%s\n{\n    int nType;\n    int nClass;\n    int nId;\n};\n\n"%v if x==XV[1] else "")+"// Makes the skill's pet")
    w(v,f'c{n:02d}',t); n+=1
