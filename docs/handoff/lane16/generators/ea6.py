import itertools
S=open('/root/s/tx/ea5.cpp').read()
A=S[S.index('        unsigned int nIndex;\n'):S.index('    }\n    }\n    return bOk;')]
V={'0':A,'r':'''        unsigned int nIndex;
        const unsigned int nFound = *sub_00000001407E4540(pTable, &nIndex, &tName);
        Value_140EA60C0* pValue = nFound != (unsigned int)g_0000000141D38140 ? &pTable->pData[nFound].tValue : nullptr;
        if (pValue)
            *pOut = *pValue;
        else
            bOk = false;
''','f':'''        const Value_140EA60C0* pValue = Find_140EA60C0(pTable, tName);
        if (pValue)
            *pOut = *pValue;
        else
            bOk = false;
''','g':'''        const Value_140EA60C0* pValue = Find_140EA60C0(pTable, tName);
        if (!pValue)
            bOk = false;
        else
            *pOut = *pValue;
''','h':'''        const Value_140EA60C0* pValue = Find2_140EA60C0(pTable, tName);
        if (pValue)
            *pOut = *pValue;
        else
            bOk = false;
''','c':'''        const Value_140EA60C0* pValue = Find_140EA60C0(pTable, tName);
        if (pValue)
        {
            *pOut = *pValue;
            continue;
        }
        bOk = false;
'''}
FN='''__forceinline Value_140EA60C0* Find_140EA60C0(Table_1407E7620* pTable, const TextView_141083170& tName)
{
    unsigned int nIndex;
    sub_00000001407E4540(pTable, &nIndex, &tName);
    if (nIndex == (unsigned int)g_0000000141D38140)
        return nullptr;
    return &pTable->pData[nIndex].tValue;
}
__forceinline Value_140EA60C0* Find2_140EA60C0(Table_1407E7620* pTable, const TextView_141083170& tName)
{
    unsigned int nIndex;
    sub_00000001407E4540(pTable, &nIndex, &tName);
    return nIndex != (unsigned int)g_0000000141D38140 ? &pTable->pData[nIndex].tValue : nullptr;
}
'''
LP='    for (unsigned long long n = nCount; n; --n, ++pId, ++pOut)\n    {\n        unsigned int nId = *pId;\n'
assert LP in S
PI='    const int* pId = (const int*)tIds.pData;\n'
L={'0':LP,'o':LP.replace('++pId, ++pOut','++pOut, ++pId'),'u':'    for (unsigned int i = 0; i < nCount; ++i)\n    {\n        unsigned int nId = pId[i];\n',
 's':'    for (unsigned int i = 0; i < nCount; ++i)\n    {\n        unsigned int nId = *(const unsigned int*)(tIds.pData + i * 4);\n','t':'    for (unsigned int i = 0; i < tIds.nCount; ++i)\n    {\n        unsigned int nId = ((const unsigned int*)tIds.pData)[i];\n','w':'    for (unsigned int i = 0; i < nCount; ++i, ++pOut)\n    {\n        unsigned int nId = pId[i];\n'}
def gen():
    for a,l,b in itertools.product(V,L,(0,1,2,3)):
        s=S.replace(A,V[a]).replace(LP,L[l])
        if a in 'fghc': s=s.replace('// Looks up each name',FN+'// Looks up each name',1)
        if l in 'ust': s=s.replace('*pOut = *pValue','pOut[i] = *pValue')
        if l in 'st': s=s.replace(PI,'')
        if b==1: s=s.replace('    if (nCount)\n    {\n','').replace('    }\n    }\n    return bOk;','    }\n    return bOk;')
        if b==2: s=s.replace('    unsigned int nCount = nValues;\n    Value_140EA60C0* pOut = pValues;\n','    Value_140EA60C0* pOut = pValues;\n    unsigned int nCount = nValues;\n')
        if b==3: s=s.replace('    Value_140EA60C0* pOut = pValues;\n','').replace('pOut[i] = ','pValues[i] = ').replace('    bool bOk = true;\n','    Value_140EA60C0* pOut = pValues;\n    bool bOk = true;\n' if l not in 'ust' else '    bool bOk = true;\n')
        yield a+l+str(b),s
