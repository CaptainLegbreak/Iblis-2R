extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001408470F0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_0000000140847080;
void sub_0000000140847080(Object_0000000140847080* pThis);   // 0x0000000140847080

struct Object_00000001408470F0
{
    char aPadding[0x120];
    void* pObject;                            // 0x120
    RefCount_00000001408470F0* pRefCount;   // 0x128
};

// 0x00000001408470F0
void sub_00000001408470F0(Object_00000001408470F0* pThis)
{
    RefCount_00000001408470F0* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_0000000140847080((Object_0000000140847080*)pThis);
}
