// iblis: std:c++17
#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);

struct IAllocator_415AEB00 { virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1414FD920;

struct Control_1414FD920
{
    virtual void S0();
    virtual void S1();
    virtual void Destroy();
    virtual void Delete();
    std::atomic<int> nStrong;                   // 0x08
    std::atomic<int> nWeak;                     // 0x0C
};

// A shared reference: the object and its control block.
struct Ref_1414FD920
{
    Object_1414FD920* pObject;
    Control_1414FD920* pControl;

    Object_1414FD920* get() const { return pObject; }
    ~Ref_1414FD920()
    {
        Control_1414FD920* pCounter = pControl;
        if (pCounter && pCounter->nStrong.fetch_sub(1) == 1)
        {
            pCounter->Destroy();
            if (pCounter->nWeak.fetch_sub(1) - 1 == 0)
                pCounter->Delete();
        }
    }
};

struct Node_1414FD920
{
    Node_1414FD920* pNext;                      // 0x00
    Ref_1414FD920 pValue;   // 0x08
};

inline unsigned long long Hash_1414FD920(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

struct Registry_1414FD920
{
    _RTL_SRWLOCK tLock;                         // 0x00
    unsigned long long nBuckets;                // 0x08
    Node_1414FD920** ppBuckets;                 // 0x10
    unsigned long long nCount;                  // 0x18

    unsigned long long EraseLocked(Object_1414FD920* pKey)
    {
        if (!ppBuckets)
            return 0;
        Node_1414FD920** ppLink = &ppBuckets[(nBuckets - 1) & Hash_1414FD920((unsigned long long)pKey)];
        for (Node_1414FD920* pNode = *ppLink; pNode && pKey != pNode->pValue.get(); pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        unsigned long long nRemoved;
        if (Node_1414FD920* pNode = *ppLink)
        {
            Node_1414FD920* pNext = pNode->pNext;
            pNode->pValue.~Ref_1414FD920();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            nRemoved = 1;
        }
        else
        {
            nRemoved = 0;
        }
        return nRemoved;
    }

    unsigned long long Remove(Ref_1414FD920 pObject);
};

// Takes the object out of the locked set; returns 1 when it was there.
// 0x00000001414FD920
unsigned long long Registry_1414FD920::Remove(Ref_1414FD920 pObject)
{
    AcquireSRWLockExclusive(&tLock);
    unsigned long long nRemoved = EraseLocked(pObject.get());
    ReleaseSRWLockExclusive(&tLock);
    return nRemoved;
}
