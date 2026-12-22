struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

// An array of shared pointers that owns its storage unless the capacity is negative.
struct Array_140567BE0
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140567BE0()
    {
        sub_0000000140548190(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct Node_140567BE0
{
    Node_140567BE0* pNext;                  // 0x00
    int nKey;                               // 0x08
    Array_140567BE0 tValue;                 // 0x10
};

inline unsigned long long Hash_140567BE0(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140567BE0** FindLink_140567BE0(Node_140567BE0** link, int key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Map_140567BE0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140567BE0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    unsigned long long Erase(const int& key)
    {
        if (!ppBuckets)
            return 0;
        int nKey = key;
        Node_140567BE0** link = FindLink_140567BE0(&ppBuckets[Hash_140567BE0(nKey) & (nBucketCount - 1)], nKey);
        Node_140567BE0* node = *link;
        if (!node)
            return 0;
        Node_140567BE0* pNext = node->pNext;
        node->~Node_140567BE0();
        sub_0000000140BB4BD0()->Free(node);
        *link = pNext;
        --nSize;
        return 1;
    }
};

struct Source_140567BE0
{
    char pad0x000[0x1F8];
    int nId;                                // 0x1F8
};

struct Object_140567BE0
{
    char pad0x000[0xF78];
    Map_140567BE0 tListeners;               // 0xF78
    _RTL_SRWLOCK tLock;                     // 0xF98

    void sub_0000000140567BE0(Source_140567BE0* const& pSource);
};

// Drops everything held for the source's id, under the lock.
// 0x0000000140567BE0
void Object_140567BE0::sub_0000000140567BE0(Source_140567BE0* const& pSource)
{
    AcquireSRWLockExclusive(&tLock);
    tListeners.Erase(pSource->nId);
    ReleaseSRWLockExclusive(&tLock);
}
