extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF7C0[];   // 0x00000001417BF7C0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Member_14111D510
{
    unsigned long long uTagged;             // 0x00, starts as the empty tag 1
    char unk0x08[0x20];
    void* p28;                              // 0x28

    void CopyConstruct(const Member_14111D510& tOther)
    {
        uTagged = 1;
        sub_00000001400781C0((Storage_1400781C0*)&uTagged, (Storage_1400781C0*)&tOther.uTagged);
        p28 = tOther.p28;
    }
};

struct Callable_14111D510
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Member_14111D510 tMember;               // 0x10
};



// Clones the callable into pWhere: copies the bound object, copies the tagged value at +0x10 over an empty one, copies +0x38, then sets the final vtable.
// 0x000000014111D510
Callable_14111D510* sub_000000014111D510(const Callable_14111D510* pThis, Callable_14111D510* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    pWhere->tMember.CopyConstruct(pThis->tMember);
    pWhere->pVtbl = g_00000001417BF7C0;
    return pWhere;
}
