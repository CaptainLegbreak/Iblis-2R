#include <intrin.h>
#include <new>

class RefCount_14054B6E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Object_14054B6E0;

// A strong reference whose copy takes a reference only while the object is still alive.
struct SharedPtr_14054B6E0
{
    Object_14054B6E0* p;
    RefCount_14054B6E0* pRefCount;

    SharedPtr_14054B6E0(const SharedPtr_14054B6E0& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            p = nullptr;
    }
    // iblis: differs the copy is declared here because the caller builds the by-value argument inline

    ~SharedPtr_14054B6E0();
};

struct Handle_14054B6E0
{
    Object_14054B6E0* p;
    RefCount_14054B6E0* pRefCount;
};

struct Request_14054B6E0
{
    Handle_14054B6E0 tTarget;           // 0x00
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    int n24;                            // 0x24

    Request_14054B6E0(SharedPtr_14054B6E0 pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond);   // 0x000000014054B6E0
};

// A growable array of requests; the top bit of the capacity word is a flag.
struct Vector_1405917C0
{
    Request_14054B6E0* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    void Reserve(unsigned long long nCount);   // 0x000000014059E2C0
};

static inline void Construct_1405917C0(Request_14054B6E0* pRequest, const SharedPtr_14054B6E0& pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond)
{
    new (pRequest) Request_14054B6E0(pTarget, pFirst, nFirst, pSecond, nSecond);
}

// Appends a request built from the arguments and returns it.
// 0x00000001405917C0
Request_14054B6E0* sub_00000001405917C0(Vector_1405917C0* pThis, const SharedPtr_14054B6E0& pTarget, void*& pFirst, int& nFirst, void*& pSecond, int& nSecond)
{
    unsigned long long nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pThis->nSize == nCapacity)
        pThis->Reserve(nCapacity + 1);
    Request_14054B6E0* pRequest = &pThis->pData[pThis->nSize];
    Construct_1405917C0(pRequest, pTarget, pFirst, nFirst, pSecond, nSecond);
    ++pThis->nSize;
    return pRequest;
}
