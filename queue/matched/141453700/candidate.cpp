// Drops the shared reference the object holds, then clears its two flags.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_0000000141453700
{
    ~SharedPtr_0000000141453700()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct Object_0000000141453700
{
    char aUnknown00[0x10];
    bool bFirst;                                // 0x10
    char aUnknown11[0xF];
    bool bSecond;                               // 0x20
    char aUnknown21[0xF];
    SharedPtr_0000000141453700 tShared;         // 0x30
};

// 0x0000000141453700
void sub_0000000141453700(Object_0000000141453700* pObject)
{
    pObject->tShared.~SharedPtr_0000000141453700();
    pObject->bSecond = false;
    pObject->bFirst = false;
}
