extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140705080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000140705080
{
    void* pObject;                              // 0x00
    RefCount_0000000140705080* pRefCount;       // 0x08

    SharedPtr_0000000140705080(SharedPtr_0000000140705080&& other)
        : pObject(other.pObject), pRefCount(other.pRefCount)
    {
        other.pObject = nullptr;
        other.pRefCount = nullptr;
    }

    ~SharedPtr_0000000140705080()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }

    void Swap(SharedPtr_0000000140705080& other)
    {
        void* pTempObject = pObject;
        pObject = other.pObject;
        other.pObject = pTempObject;
        RefCount_0000000140705080* pTempRefCount = pRefCount;
        pRefCount = other.pRefCount;
        other.pRefCount = pTempRefCount;
    }

    SharedPtr_0000000140705080& operator=(SharedPtr_0000000140705080&& other)
    {
        SharedPtr_0000000140705080(static_cast<SharedPtr_0000000140705080&&>(other)).Swap(*this);
        return *this;
    }
};

struct Handle_0000000140705080
{
    int nId;                                    // 0x00
    SharedPtr_0000000140705080 ref;             // 0x08

    Handle_0000000140705080& operator=(Handle_0000000140705080&& other);
};

// Move-assigns the id and the shared reference, dropping the old reference.
// 0x0000000140705080
Handle_0000000140705080& Handle_0000000140705080::operator=(Handle_0000000140705080&& other)
{
    nId = other.nId;
    ref = static_cast<SharedPtr_0000000140705080&&>(other.ref);
    return *this;
}
