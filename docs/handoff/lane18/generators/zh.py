from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1404665B0'; s=open(f'{W}{v}/c29.cpp').read()
i=s.index("            const Key_"); j=s.index("        }\n",i); X=s[i:j]
XV=[X,f"            SetTargetId(pUnit, pTarget->id);\n            const Key_{v} tKey = {{ pTarget->dwUnitType, 0, 0 }};\n            SetTargetType(pUnit, tKey.nType);\n",f"            SetTargetId(pUnit, pTarget->id);\n            Key_{v} tKey;\n            tKey.nType = pTarget->dwUnitType;\n            SetTargetType(pUnit, tKey.nType);\n",f"            SetTargetId(pUnit, pTarget->id);\n            Key_{v} tKey(*(const Key_{v}*)pTarget);\n            SetTargetType(pUnit, tKey.nType);\n"]
i=s.index("    D2UnitStrc* pTarget = nullptr;\n    if (!pPath)"); j=s.index("}\ninline void SetTargetId"); G=s[i:j]
GV=[G,"    D2UnitStrc* pTarget = nullptr;\n    if (pPath)\n    {\n        if (pPath->pTarget != pUnit)\n            pTarget = pPath->pTarget;\n    }\n    return pTarget;\n",
"    D2UnitStrc* pTarget = nullptr;\n    if (pPath)\n    {\n        D2UnitStrc* const pUsed = pPath->pTarget;\n        if (pUsed != pUnit)\n            pTarget = pUsed;\n    }\n    return pTarget;\n",
"    if (!pPath || pPath->pTarget == pUnit)\n        return nullptr;\n    return pPath->pTarget;\n",
"    D2UnitStrc* pTarget = pPath ? pPath->pTarget : nullptr;\n    return pTarget == pUnit ? nullptr : pTarget;\n",
"    D2UnitStrc* pTarget = nullptr;\n    if (pPath)\n        pTarget = pPath->pTarget == pUnit ? nullptr : pPath->pTarget;\n    return pTarget;\n",
"    if (pPath)\n    {\n        D2UnitStrc* pTarget = pPath->pTarget;\n        if (pTarget != pUnit)\n            return pTarget;\n    }\n    return nullptr;\n"]
n=0
for g,x in itertools.product(GV,XV):
    w(v,f'd{n:02d}',rep(rep(s,G,g),X,x)); n+=1
