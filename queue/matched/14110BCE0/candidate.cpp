struct CriticalSection_14110BCE0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_14110BCE0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_14110BCE0* pCriticalSection);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TaggedSlot140405C70;
void sub_0000000140405C70(TaggedSlot140405C70* pSlot);   // 0x0000000140405C70

struct Node_14110BCE0
{
    Node_14110BCE0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    char aValue[0x10];                      // 0x10
};

struct Map_14110BCE0
{
    char unk0x00[0x08];
    unsigned long long nBucketCount;        // 0x08
    Node_14110BCE0** ppBuckets;             // 0x10
    unsigned long long nSize;               // 0x18
    char unk0x20[0x28 - 0x20];
    CriticalSection_14110BCE0 tLock;        // 0x28

    void Clear();
};

// Under the lock, frees every node (destroying its value) and empties every bucket.
// 0x000000014110BCE0
void Map_14110BCE0::Clear()
{
    EnterCriticalSection(&tLock);
    if (ppBuckets)
    {
        for (unsigned long long i = 0; i < nBucketCount; ++i)
        {
            Node_14110BCE0* pNode = ppBuckets[i];
            while (pNode)
            {
                Node_14110BCE0* pNext = pNode->pNext;
                sub_0000000140405C70((TaggedSlot140405C70*)pNode->aValue);
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets[i] = nullptr;
        }
    }
    nSize = 0;
    LeaveCriticalSection(&tLock);
}
