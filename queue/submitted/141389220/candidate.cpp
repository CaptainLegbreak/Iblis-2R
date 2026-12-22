extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1413A5F10
{
    void sub_00000001413A5F10();   // 0x00000001413A5F10
};

class RefCount_141389220
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void Decrement()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }
};

struct SharedPtr_141389220
{
    void* pObject;                  // 0x00
    RefCount_141389220* pRefCount;  // 0x08

    ~SharedPtr_141389220()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct String_141389220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_141389220()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct SharedNode_141389220
{
    SharedNode_141389220* pNext;    // 0x00
    unsigned long long nKey;        // 0x08
    SharedPtr_141389220 tValue;     // 0x10
};

struct StringNode_141389220
{
    StringNode_141389220* pNext;    // 0x00
    unsigned long long nKey;        // 0x08
    String_141389220 tValue;        // 0x10
};

template <class Node> struct Map_141389220
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct ILock_141389220
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_141389220
{
    ILock_141389220* pLock;
    Guard_141389220(ILock_141389220* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141389220() { pLock->Unlock(); }
};

struct Object_141389220
{
    char aUnk00[0x20];
    ILock_141389220* pLock;                         // 0x20
    char aUnk28[0x78];
    Object_1413A5F10 tEntries;                      // 0xA0
    char aUnkA1[0x2b8 - 0xa1];
    bool bLoaded;                                   // 0x2B8
    char aUnk2B9[7];
    Map_141389220<StringNode_141389220> tNames;     // 0x2C0
    char aUnk2D8[8];
    Map_141389220<SharedNode_141389220> tShared;    // 0x2E0
};

// 0x0000000141389220
void sub_0000000141389220(Object_141389220* pThis)
{
    Guard_141389220 tGuard(pThis->pLock);
    pThis->tShared.Clear();
    pThis->tNames.Clear();
    pThis->tEntries.sub_00000001413A5F10();
    pThis->bLoaded = false;
}
