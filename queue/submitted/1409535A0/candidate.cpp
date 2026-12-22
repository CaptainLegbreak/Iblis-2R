extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Counted_00000001409535A0
{
    virtual void Destroy(int nFlags);
    volatile long nUses;    // 0x08
    char a0C[0x2C];
    int nId;                // 0x38
    void AddRef() { _InterlockedIncrement(&nUses); }
    long Dec() { return _InterlockedExchangeAdd(&nUses, -1); }
};

__forceinline void Add(Counted_00000001409535A0* p) { if (p) _InterlockedIncrement(&p->nUses); }
struct Manager_1409535A0;
extern void* g_00000001419ADDE0;   // 0x00000001419ADDE0
void sub_000000014092DD10(Manager_1409535A0* pManager, int nId);   // 0x000000014092DD10

struct Owner_00000001409535A0
{
    unsigned char a00[0x18];
    Counted_00000001409535A0* pTarget;  // 0x18
    unsigned char a20[0x18];
    void* p38;                          // 0x38
};

// Reports the target's id to the manager when the owner is in use.
// 0x00000001409535A0
void sub_00000001409535A0(Owner_00000001409535A0* pThis)
{
    if (pThis->p38 == nullptr)
        return;
    Manager_1409535A0* pManager = (*(Manager_1409535A0**)&g_00000001419ADDE0);
    Counted_00000001409535A0* pTarget_ = pThis->pTarget; Counted_00000001409535A0*& pTarget = pTarget_; if (pTarget) _InterlockedIncrement(&pTarget->nUses); sub_000000014092DD10(pManager, pTarget->nId);
    if (_InterlockedExchangeAdd(&pTarget->nUses, -1) == 1)
    {
        pTarget->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pTarget, 0);
        else
            sub_00000001407E3030(pTarget, 0);
    }
}
