#include <intrin.h>
#include <new>

class RefCount_1404DCE80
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

struct Object_1404DCE80;

// A strong reference whose copy takes a reference only while the object is still alive.
struct SharedPtr_1404DCE80
{
    Object_1404DCE80* p;
    RefCount_1404DCE80* pRefCount;

    SharedPtr_1404DCE80(const SharedPtr_1404DCE80& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            p = nullptr;
    }
    // iblis: differs the copy is declared here because the caller builds the by-value argument inline

    ~SharedPtr_1404DCE80();
};

struct Handle_1404DCE80
{
    Object_1404DCE80* p;
    RefCount_1404DCE80* pRefCount;
};

struct Request_1404DCE80
{
    Handle_1404DCE80 tTarget;           // 0x00
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    int n24;                            // 0x24

    Request_1404DCE80(SharedPtr_1404DCE80 pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond);   // 0x00000001404DCE80
};

// A growable array of requests; the top bit of the capacity word is a flag.
struct Vector_140522E30
{
    Request_1404DCE80* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    void Reserve(unsigned long long nCount);   // 0x000000014052F990
};

static inline void Construct_140522E30(Request_1404DCE80* pRequest, const SharedPtr_1404DCE80& pTarget, void* pFirst, int nFirst, void* pSecond, int nSecond)
{
    new (pRequest) Request_1404DCE80(pTarget, pFirst, nFirst, pSecond, nSecond);
}

// Appends a request built from the arguments and returns it.
// 0x0000000140522E30
Request_1404DCE80* sub_0000000140522E30(Vector_140522E30* pThis, const SharedPtr_1404DCE80& pTarget, void*& pFirst, int& nFirst, void*& pSecond, int& nSecond)
{
    unsigned long long nCapacity = pThis->nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (pThis->nSize == nCapacity)
        pThis->Reserve(nCapacity + 1);
    Request_1404DCE80* pRequest = &pThis->pData[pThis->nSize];
    Construct_140522E30(pRequest, pTarget, pFirst, nFirst, pSecond, nSecond);
    ++pThis->nSize;
    return pRequest;
}
