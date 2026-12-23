from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open(W+'1402C1170/d1.cpp').read()
i=s.index("            const int* pMax ="); j=s.index("        }\n    }\n    return",i)
O=s[i:j]
G="DATATBLS_GetDataTables(pUnit->nVersion)"
V=[f"            const int* pMax = {G}->pMaxLevel;\n            nResult = Min(Max(nLevel, 0), *pMax);\n",
f"            const D2DataTablesStrc* pTables = {G};\n            nResult = nLevel > 0 ? nLevel : 0;\n            if (nResult >= *pTables->pMaxLevel)\n                nResult = *pTables->pMaxLevel;\n",
f"            nResult = Clamp(nLevel, 0, *{G}->pMaxLevel);\n",
f"            nResult = nLevel > 0 ? nLevel : 0;\n            if (nResult >= *{G}->pMaxLevel)\n                nResult = *{G}->pMaxLevel;\n",
f"            nResult = nLevel > 0 ? nLevel : 0;\n            const int* pMax = {G}->pMaxLevel;\n            nResult = *(nResult < *pMax ? &nResult : pMax);\n",
f"            const int* pMax = {G}->pMaxLevel;\n            nResult = nLevel > 0 ? nLevel : 0;\n            const int* pBetter = &nResult;\n            if (nResult >= *pMax)\n                pBetter = pMax;\n            nResult = *pBetter;\n",
f"            const int* pMax = {G}->pMaxLevel;\n            nResult = ClampLevel(nLevel, pMax);\n",
f"            nResult = MaxLevel(pUnit, nLevel);\n"]
H='''inline const int& Clamp(const int& n, const int& nLow, const int& nHigh) { return n < nLow ? nLow : nHigh < n ? nHigh : n; }
inline int ClampLevel(int n, const int* pMax)
{
    int nResult = n > 0 ? n : 0;
    if (nResult < *pMax)
        return nResult;
    return *pMax;
}
'''
H2='''inline int MaxLevel(Game_140291B00* pUnit, int nLevel)
{
    const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
    int nResult = nLevel > 0 ? nLevel : 0;
    if (nResult < *pMax)
        return nResult;
    return *pMax;
}
'''
for n,x in enumerate(V):
    w('1402C1170',f'e{n}',s.replace(O,x).replace("// A skill formula's",H+H2+"\n// A skill formula's"))
