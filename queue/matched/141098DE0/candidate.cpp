extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2150[];   // 0x00000001416D2150

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Member_141098DE0
{
    unsigned long long uTagged;             // 0x00, starts as the empty tag 1
    char unk0x08[0x20];
    void* p28;                              // 0x28

    void CopyConstruct(const Member_141098DE0& tOther)
    {
        uTagged = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)&uTagged, (Storage_14006E5A0*)&tOther.uTagged);
        p28 = tOther.p28;
    }
};

struct Callable_141098DE0
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Member_141098DE0 tMember;               // 0x10
};



// Clones the callable into pWhere: copies the bound object, copies the tagged value at +0x10 over an empty one, copies +0x38, then sets the final vtable.
// 0x0000000141098DE0
Callable_141098DE0* sub_0000000141098DE0(const Callable_141098DE0* pThis, Callable_141098DE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    pWhere->tMember.CopyConstruct(pThis->tMember);
    pWhere->pVtbl = g_00000001416D2150;
    return pWhere;
}
