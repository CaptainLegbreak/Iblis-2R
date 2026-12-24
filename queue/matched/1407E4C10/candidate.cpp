// Drops the shared reference held at +0x30 (std::shared_ptr control block: dispose on the last use, destroy on the
// last weak reference), then destroys the object held at +0x20 when there is one.

#include <intrin.h>

struct RefCountBase_1407E4C10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Object_1407E4C10
{
    const void* volatile pVtbl;   // 0x00
    char unk0x08[0x18];
    void* pOwned;   // 0x20
    void* unk0x28;
    RefCountBase_1407E4C10* volatile pRep;   // 0x30
};
void sub_000000014081A630(void* pOwned, int nFlags);   // 0x000000014081A630
// iblis: differs it destroys the object passed in rcx, which the units declaring it void() leave out

extern const char g_000000014166CD98[];   // 0x000000014166CD98

// 0x00000001407E4C10
void sub_00000001407E4C10(Object_1407E4C10* pThis)
{
    pThis->pVtbl = g_000000014166CD98;
    RefCountBase_1407E4C10* pRep = pThis->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    if (pThis->pOwned)
    {
        sub_000000014081A630(pThis->pOwned, 1);
    }
}
