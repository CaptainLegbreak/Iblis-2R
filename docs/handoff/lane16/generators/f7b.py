import sys; sys.path.insert(0,'/root/s/tx'); import f7,re
def gen():
    s0=next(f7.gen())[1]
    i=s0.index('inline void Assign_140786D20'); j=s0.index('\n}\n',i)+3
    for k in range(4):
        s=s0[:i]+s0[j:]
        s=s.replace('struct TextBlock_','struct SharedRef_00000001405A5060\n{\n    Shared_00000001405A5060* pShared;\n};\nvoid sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780\nstruct TextBlock_',1) if 0 else s
        s=re.sub(r'(?m)^inline void Release_140786D20','struct SharedRef_00000001405A5060\n{\n    Shared_00000001405A5060* pShared;\n};\nvoid sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780\n\ninline void Release_140786D20',s,1)
        a=re.search(r'        if \(.*\n            Assign_140786D20\(.*\n',s)[0]
        b=['        if (pNode == pMap->ppBuckets[nIndex])\n            sub_00000001405AD780((SharedRef_00000001405A5060*)&pMap->ppBuckets[nIndex], tNext.p);\n','        SharedRef_00000001405A5060* pHead = (SharedRef_00000001405A5060*)&pMap->ppBuckets[nIndex];\n        if (pHead->pShared == pNode)\n            sub_00000001405AD780(pHead, tNext.p);\n','        SharedRef_00000001405A5060* pHead = (SharedRef_00000001405A5060*)&pMap->ppBuckets[nIndex];\n        if (pNode == pHead->pShared)\n            sub_00000001405AD780(pHead, tNext.p);\n','        if (pMap->ppBuckets[nIndex] == pNode)\n            sub_00000001405AD780((SharedRef_00000001405A5060*)&pMap->ppBuckets[nIndex], tNext.p);\n'][k]
        yield k,s.replace(a,b)
