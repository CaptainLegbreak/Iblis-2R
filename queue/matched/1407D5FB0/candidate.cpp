extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5FB0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_00000001407D5F40;
void sub_00000001407D5F40(Object_00000001407D5F40* pThis);   // 0x00000001407D5F40

struct Object_00000001407D5FB0
{
    char aPadding[0x120];
    void* pObject;                            // 0x120
    RefCount_00000001407D5FB0* pRefCount;   // 0x128
};

// 0x00000001407D5FB0
void sub_00000001407D5FB0(Object_00000001407D5FB0* pThis)
{
    RefCount_00000001407D5FB0* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_00000001407D5F40((Object_00000001407D5F40*)pThis);
}
