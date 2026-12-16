// Drops the shared reference the object holds, then clears its two flags.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001414E1D30
{
    ~SharedPtr_00000001414E1D30()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct Object_00000001414E1D30
{
    char aUnknown00[0x10];
    bool bFirst;                                // 0x10
    char aUnknown11[0xF];
    bool bSecond;                               // 0x20
    char aUnknown21[0xF];
    SharedPtr_00000001414E1D30 tShared;         // 0x30
};

// 0x00000001414E1D30
void sub_00000001414E1D30(Object_00000001414E1D30* pObject)
{
    pObject->tShared.~SharedPtr_00000001414E1D30();
    pObject->bSecond = false;
    pObject->bFirst = false;
}
