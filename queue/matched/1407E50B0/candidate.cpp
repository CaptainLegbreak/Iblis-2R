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

struct SharedRef_1407E50B0
{
    void* pValue;                              // 0x00
    RefCount_000000014006BF60* pRefCount;      // 0x08
};

// The shared reference's inline release (the form 0x14006BF60 verified).
__forceinline void ReleaseShared_1407E50B0(SharedRef_1407E50B0* pRef)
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

struct Owner_1407E5200;
void sub_00000001407E5200(Owner_1407E5200* pOwner);   // 0x00000001407E5200
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890

extern void* g_000000014166C6D0[];   // 0x000000014166C6D0

struct Object_1407E50B0
{
    void** volatile pVtbl;                     // 0x000 volatile stands in for the compiler-written vptr
    SharedRef_1407E50B0 tShared08;             // 0x008
    SharedRef_1407E50B0 tShared18;             // 0x018
    SharedRef_1407E50B0 tShared28;             // 0x028
    char aOwner38[0x3D0 - 0x38];               // 0x038 Owner_1407E5200
    sub_00000001409198E0Strc* pBlock3D0;       // 0x3D0
    char aPad3D8[0x418 - 0x3D8];
    char aMessage418[0x10];                    // 0x418 Object_0000000140930360
};

// 0x00000001407E50B0
void sub_00000001407E50B0(Object_1407E50B0* pThis)
{ Object_1407E50B0*& l_pThis = pThis;
    l_pThis->pVtbl = g_000000014166C6D0;
    sub_00000001407E4890((Object_0000000140930360*)l_pThis->aMessage418);
    if (l_pThis->pBlock3D0)
        sub_00000001409198E0(l_pThis->pBlock3D0);
    sub_00000001407E5200((Owner_1407E5200*)l_pThis->aOwner38);
    ReleaseShared_1407E50B0(&l_pThis->tShared28);
    ReleaseShared_1407E50B0(&l_pThis->tShared18);
    ReleaseShared_1407E50B0(&l_pThis->tShared08);
}
