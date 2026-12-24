struct CriticalSection_141087920
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_141087920* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_141087920* pCriticalSection);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

struct Node_141087920
{
    Node_141087920* pNext;                  // 0x00
    void* pKey;                             // 0x08
    char aValue[0x10];                      // 0x10
};

struct Map_141087920
{
    char unk0x00[0x08];
    unsigned long long nBucketCount;        // 0x08
    Node_141087920** ppBuckets;             // 0x10
    unsigned long long nSize;               // 0x18
    char unk0x20[0x28 - 0x20];
    CriticalSection_141087920 tLock;        // 0x28

    void Clear();
};

// Under the lock, frees every node (destroying its value) and empties every bucket.
// 0x0000000141087920
void Map_141087920::Clear()
{
    EnterCriticalSection(&tLock);
    if (ppBuckets)
    {
        for (unsigned long long i = 0; i < nBucketCount; ++i)
        {
            Node_141087920* pNode = ppBuckets[i];
            while (pNode)
            {
                Node_141087920* pNext = pNode->pNext;
                sub_000000014007E4D0((TaggedSlot14007E4D0*)pNode->aValue);
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            ppBuckets[i] = nullptr;
        }
    }
    nSize = 0;
    LeaveCriticalSection(&tLock);
}
