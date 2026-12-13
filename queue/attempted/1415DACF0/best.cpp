// Registers g_141EBD580 with the object's owner, then drops the reference held in g_141EBD588.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

void* sub_000000014131BF80(void* pObject);              // 0x000000014131BF80
void sub_000000014131FE00(void* pOwner, void* pEntry);  // 0x000000014131FE00

struct RefCount_00000001415DACF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern char g_0000000141EBD580[];                          // 0x0000000141EBD580
extern RefCount_00000001415DACF0* g_0000000141EBD588;      // 0x0000000141EBD588

// 0x00000001415DACF0
void sub_00000001415DACF0(void* pObject)
{
    sub_000000014131FE00(sub_000000014131BF80(pObject), g_0000000141EBD580);
    RefCount_00000001415DACF0* pRep = g_0000000141EBD588;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                pRep->DeleteThis();
        }
    }
}
