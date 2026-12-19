// Ported by tools/clone_port.py from the verified 0x0000000140374820 (sub_0000000140374820): the same code once relocations are masked.
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
// 0x0000000140085E30
void Member_140079D20(D2BucketTable* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned long long i=0; i<pTable->nBucketCount; ++i)
        {
            D2BucketNode* pNode = pTable->pBuckets[i];
            while (pNode)
            {
                D2BucketNode* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        auto* pBuckets = pTable->pBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pTable->pBuckets = nullptr;
    }
}
