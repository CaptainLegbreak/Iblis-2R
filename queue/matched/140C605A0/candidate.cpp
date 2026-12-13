extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_0000000141790760[];   // 0x0000000141790760

#pragma pack(push, 4)
struct Object_00000001410F4E20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)

void sub_00000001411765B0(Object_00000001410F4E20* pThis, const Object_00000001410F4E20* pOther);   // 0x00000001411765B0

struct Bound_140C605A0
{
    Object_00000001410F4E20 tObject;        // 0x00
    char unk0x24[0x28 - 0x24];
    void* pTail;                            // 0x28
};
struct Event140C605A0
{
    void** pVTable;                         // 0x00
    Bound_140C605A0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C605A0(Bound_140C605A0* pTo, const Bound_140C605A0* pFrom)
{
    Object_00000001410F4E20* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    sub_00000001411765B0(pObject, &pFrom->tObject);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the object starts empty and is copied from the source's, then the tail pointer.
// 0x0000000140C605A0
Event140C605A0* sub_0000000140C605A0(const Event140C605A0* pThis, Event140C605A0* pWhere)
{
    const Bound_140C605A0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C605A0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141790760;
    return pWhere;
}
