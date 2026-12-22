#include <intrin.h>

// A shared reference's control block (as in 0x14006BF60): slot 2 destroys the value, slot 3 frees the block.
class RefCount_000000014006BF60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_140856260
{
    void* pValue;                              // 0x00
    RefCount_000000014006BF60* pRefCount;      // 0x08
};

// The shared reference's inline release (the form 0x14006BF60 verified).
__forceinline void ReleaseShared_140856260(SharedRef_140856260* pRef)
{
    RefCount_000000014006BF60* pRefCount = pRef->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}

struct Owner_1408563B0;
void sub_00000001408563B0(Owner_1408563B0* pOwner);   // 0x00000001408563B0
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40

extern void* g_00000001417598A0[];   // 0x00000001417598A0

struct Object_140856260
{
    void** volatile pVtbl;                     // 0x000 volatile stands in for the compiler-written vptr
    SharedRef_140856260 tShared08;             // 0x008
    SharedRef_140856260 tShared18;             // 0x018
    SharedRef_140856260 tShared28;             // 0x028
    char aOwner38[0x3D0 - 0x38];               // 0x038 Owner_1408563B0
    sub_000000014098C480Strc* pBlock3D0;       // 0x3D0
    char aPad3D8[0x418 - 0x3D8];
    char aMessage418[0x10];                    // 0x418 Object_00000001409A2FA0
};

// 0x0000000140856260
void sub_0000000140856260(Object_140856260* pThis)
{ Object_140856260*& l_pThis = pThis;
    l_pThis->pVtbl = g_00000001417598A0;
    sub_0000000140855A40((Object_00000001409A2FA0*)l_pThis->aMessage418);
    if (l_pThis->pBlock3D0)
        sub_000000014098C480(l_pThis->pBlock3D0);
    sub_00000001408563B0((Owner_1408563B0*)l_pThis->aOwner38);
    ReleaseShared_140856260(&l_pThis->tShared28);
    ReleaseShared_140856260(&l_pThis->tShared18);
    ReleaseShared_140856260(&l_pThis->tShared08);
}
