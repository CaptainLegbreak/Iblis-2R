import itertools
S=open('/root/s/tx/1407EF9F0.cpp').read()
A='''    ClassNode_1407EF9F0* pNode = pMap->ppBuckets[nIndex];
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))
            break;
    }
'''
assert A in S
CMP='if (pShared == pOld)'
sig='__forceinline ClassNode_1407EF9F0* Find_1407EF9F0(ClassNode_1407EF9F0* pNode, unsigned int nHash, const Text_1407E5650& tName)\n'
F={'br':None,
'ret':'{\n    for (; pNode; pNode = pNode->pNext)\n    {\n        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))\n            return pNode;\n    }\n    return nullptr;\n}\n',
'retn':'{\n    for (; pNode; pNode = pNode->pNext)\n    {\n        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))\n            break;\n    }\n    return pNode;\n}\n',
'wh':'{\n    while (pNode && !(pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName)))\n        pNode = pNode->pNext;\n    return pNode;\n}\n',
'res':'{\n    ClassNode_1407EF9F0* pFound = nullptr;\n    for (; pNode; pNode = pNode->pNext)\n    {\n        if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))\n        {\n            pFound = pNode;\n            break;\n        }\n    }\n    return pFound;\n}\n',
'do':'{\n    if (pNode)\n    {\n        do\n        {\n            if (pNode->nHash == nHash && sub_00000001407E5650(pNode->tName, tName))\n                return pNode;\n            pNode = pNode->pNext;\n        } while (pNode);\n    }\n    return nullptr;\n}\n'}
E={'if':'    if (!pNode)\n        return false;\n','eqn':'    if (pNode == nullptr)\n        return false;\n'}
def gen():
    for f,e,c,ref,d in itertools.product(F,E,(0,1,2),(0,1,2),(0,1)):
        s=S
        if F[f]:
            s=s.replace(A,'    ClassNode_1407EF9F0* pNode = Find_1407EF9F0(pMap->ppBuckets[nIndex], nHash, tName);\n').replace('// 0x00000001407EF9F0\n',sig+F[f]+'// 0x00000001407EF9F0\n',1)
        s=s.replace(E['if'],E[e])
        if c==1: s=s.replace(CMP,'if (pOld == pShared)')
        if c==2: s=s.replace('        return;\n    if (pShared)\n','        return;\n    if (pShared)\n').replace('    if (pShared == pOld)\n        return;\n    if (pShared)\n    {\n        _InterlockedIncrement(&pShared->nRefs);\n        pOld = pRef;\n    }\n    pRef = pShared;\n    Release_1407EF9F0(pOld);\n','    if (pRef != pShared)\n    {\n        if (pShared)\n            _InterlockedIncrement(&pShared->nRefs);\n        ClassNode_1407EF9F0* pOld = pRef;\n        pRef = pShared;\n        Release_1407EF9F0(pOld);\n    }\n').replace('{\n    ClassNode_1407EF9F0* pOld = pRef;\n    if (pRef','{\n    if (pRef')
        if ref==1: s=s.replace('LocalRef_1407EF9F0 tNext(pNode->pNext);','const LocalRef_1407EF9F0 tNext(pNode->pNext);')
        if ref==2: s=s.replace('if (pMap->ppBuckets[nIndex] == pNode)\n            Assign_1407EF9F0(pMap->ppBuckets[nIndex], tNext.p);','ClassNode_1407EF9F0*& pBucket = pMap->ppBuckets[nIndex];\n        if (pBucket == pNode)\n            Assign_1407EF9F0(pBucket, tNext.p);')
        if d: s=s.replace('pMap->ppBuckets[nIndex] == pNode','pNode == pMap->ppBuckets[nIndex]').replace('pBucket == pNode','pNode == pBucket')
        yield f+e+str(c)+str(ref)+str(d),s
