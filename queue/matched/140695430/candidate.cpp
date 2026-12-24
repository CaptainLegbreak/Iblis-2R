
#include <intrin.h>

class RefCount_0000000140695430
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000140695430
{
    void* pObject;                              // 0x00
    RefCount_0000000140695430* pRefCount;       // 0x08

    SharedPtr_0000000140695430(SharedPtr_0000000140695430&& other)
        : pObject(other.pObject), pRefCount(other.pRefCount)
    {
        other.pObject = nullptr;
        other.pRefCount = nullptr;
    }

    ~SharedPtr_0000000140695430()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }

    void Swap(SharedPtr_0000000140695430& other)
    {
        void* pTempObject = pObject;
        pObject = other.pObject;
        other.pObject = pTempObject;
        RefCount_0000000140695430* pTempRefCount = pRefCount;
        pRefCount = other.pRefCount;
        other.pRefCount = pTempRefCount;
    }

    SharedPtr_0000000140695430& operator=(SharedPtr_0000000140695430&& other)
    {
        SharedPtr_0000000140695430(static_cast<SharedPtr_0000000140695430&&>(other)).Swap(*this);
        return *this;
    }
};

struct Handle_0000000140695430
{
    int nId;                                    // 0x00
    SharedPtr_0000000140695430 ref;             // 0x08

    Handle_0000000140695430& operator=(Handle_0000000140695430&& other);
};

// Move-assigns the id and the shared reference, dropping the old reference.
// 0x0000000140695430
Handle_0000000140695430& Handle_0000000140695430::operator=(Handle_0000000140695430&& other)
{
    nId = other.nId;
    ref = static_cast<SharedPtr_0000000140695430&&>(other.ref);
    return *this;
}
