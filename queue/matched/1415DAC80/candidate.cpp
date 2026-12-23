// 0x00000001415DAC80  lane 2r-djd1
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1415DAC80
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131FE00(void* pContext, void** ppObject);   // 0x000000014131FE00
struct Shared_1413200F0;
extern Shared_1413200F0 g_0000000141EBD590;   // 0x0000000141EBD590
extern RefCount_1415DAC80* g_0000000141EBD598;   // 0x0000000141EBD598

// 0x00000001415DAC80
void sub_00000001415DAC80(void* pObject)
{
    void* pContext = sub_000000014131BF80(pObject);
    sub_000000014131FE00(pContext, (void**)&g_0000000141EBD590);
    RefCount_1415DAC80* pRefCount = g_0000000141EBD598;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
