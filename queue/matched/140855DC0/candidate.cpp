// Drops the shared reference held at +0x30 (std::shared_ptr control block: dispose on the last use, destroy on the
// last weak reference), then destroys the object held at +0x20 when there is one.

#include <intrin.h>

struct RefCountBase_140855DC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Object_140855DC0
{
    const void* volatile pVtbl;   // 0x00
    char unk0x08[0x18];
    void* pOwned;   // 0x20
    void* unk0x28;
    RefCountBase_140855DC0* volatile pRep;   // 0x30
};
void sub_000000014088BA30(void* pOwned, int nFlags);   // 0x000000014088BA30
// iblis: differs it destroys the object passed in rcx, which the units declaring it void() leave out

extern const char g_0000000141759F28[];   // 0x0000000141759F28

// 0x0000000140855DC0
void sub_0000000140855DC0(Object_140855DC0* pThis)
{
    pThis->pVtbl = g_0000000141759F28;
    RefCountBase_140855DC0* pRep = pThis->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    if (pThis->pOwned)
    {
        sub_000000014088BA30(pThis->pOwned, 1);
    }
}
