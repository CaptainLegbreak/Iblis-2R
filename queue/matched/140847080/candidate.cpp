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

void sub_0000000140066270(void* pThis);   // 0x0000000140066270

struct Object_0000000140847080
{
    char aPadding[0x108];
    void* pObject;                            // 0x108
    RefCount_0000000140847080* pRefCount;   // 0x110
};

// 0x0000000140847080
void sub_0000000140847080(Object_0000000140847080* pThis)
{
    RefCount_0000000140847080* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_0000000140066270(pThis);
}
