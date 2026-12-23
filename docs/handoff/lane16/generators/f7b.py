import sys; sys.path.insert(0,'/root/s/tx'); import f7,re
def gen():
    s0=next(f7.gen())[1]
    i=s0.index('inline void Assign_1407F7E40'); j=s0.index('\n}\n',i)+3
    for k in range(4):
        s=s0[:i]+s0[j:]
        s=s.replace('struct TextBlock_','struct SharedRef_0000000140614050\n{\n    Shared_0000000140614050* pShared;\n};\nvoid sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0\nstruct TextBlock_',1) if 0 else s
        s=re.sub(r'(?m)^inline void Release_1407F7E40','struct SharedRef_0000000140614050\n{\n    Shared_0000000140614050* pShared;\n};\nvoid sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0\n\ninline void Release_1407F7E40',s,1)
        a=re.search(r'        if \(.*\n            Assign_1407F7E40\(.*\n',s)[0]
        b=['        if (pNode == pMap->ppBuckets[nIndex])\n            sub_000000014061D0E0((SharedRef_0000000140614050*)&pMap->ppBuckets[nIndex], tNext.p);\n','        SharedRef_0000000140614050* pHead = (SharedRef_0000000140614050*)&pMap->ppBuckets[nIndex];\n        if (pHead->pShared == pNode)\n            sub_000000014061D0E0(pHead, tNext.p);\n','        SharedRef_0000000140614050* pHead = (SharedRef_0000000140614050*)&pMap->ppBuckets[nIndex];\n        if (pNode == pHead->pShared)\n            sub_000000014061D0E0(pHead, tNext.p);\n','        if (pMap->ppBuckets[nIndex] == pNode)\n            sub_000000014061D0E0((SharedRef_0000000140614050*)&pMap->ppBuckets[nIndex], tNext.p);\n'][k]
        yield k,s.replace(a,b)
