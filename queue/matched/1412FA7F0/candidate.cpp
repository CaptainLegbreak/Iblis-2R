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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1413171D0
{
    void sub_00000001413171D0();   // 0x00000001413171D0
};

class RefCount_1412FA7F0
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

struct SharedPtr_1412FA7F0
{
    void* pObject;                  // 0x00
    RefCount_1412FA7F0* pRefCount;  // 0x08

    ~SharedPtr_1412FA7F0()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct String_1412FA7F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_1412FA7F0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct SharedNode_1412FA7F0
{
    SharedNode_1412FA7F0* pNext;    // 0x00
    unsigned long long nKey;        // 0x08
    SharedPtr_1412FA7F0 tValue;     // 0x10
};

struct StringNode_1412FA7F0
{
    StringNode_1412FA7F0* pNext;    // 0x00
    unsigned long long nKey;        // 0x08
    String_1412FA7F0 tValue;        // 0x10
};

template <class Node> struct Map_1412FA7F0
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
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct ILock_1412FA7F0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);
    virtual void Unlock();
};

struct Guard_1412FA7F0
{
    ILock_1412FA7F0* pLock;
    Guard_1412FA7F0(ILock_1412FA7F0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412FA7F0() { pLock->Unlock(); }
};

struct Object_1412FA7F0
{
    char aUnk00[0x20];
    ILock_1412FA7F0* pLock;                         // 0x20
    char aUnk28[0x78];
    Object_1413171D0 tEntries;                      // 0xA0
    char aUnkA1[0x2C0 - 0xa1];
    bool bLoaded;                                   // 0x2B8
    char aUnk2B9[7];
    Map_1412FA7F0<StringNode_1412FA7F0> tNames;     // 0x2C0
    char aUnk2D8[8];
    Map_1412FA7F0<SharedNode_1412FA7F0> tShared;    // 0x2E0
};

// 0x00000001412FA7F0
void sub_00000001412FA7F0(Object_1412FA7F0* pThis)
{
    Guard_1412FA7F0 tGuard(pThis->pLock);
    pThis->tShared.Clear();
    pThis->tNames.Clear();
    pThis->tEntries.sub_00000001413171D0();
    pThis->bLoaded = false;
}
