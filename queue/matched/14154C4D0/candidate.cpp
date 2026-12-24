// 0x000000014154C4D0  lane 2r-djd1
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_14154C4D0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

void* sub_00000001412959D0(void* pObject);   // 0x00000001412959D0
void sub_0000000141299850(void* pContext, void** ppObject);   // 0x0000000141299850
struct Shared_14129A080;
extern Shared_14129A080 g_0000000141DCE1B0;   // 0x0000000141DCE1B0
extern RefCount_14154C4D0* g_0000000141DCE1B8;   // 0x0000000141DCE1B8

// 0x000000014154C4D0
void sub_000000014154C4D0(void* pObject)
{
    void* pContext = sub_00000001412959D0(pObject);
    sub_0000000141299850(pContext, (void**)&g_0000000141DCE1B0);
    RefCount_14154C4D0* pRefCount = g_0000000141DCE1B8;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
