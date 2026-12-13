extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417BF760[];   // 0x00000001417BF760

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

struct Bound_14111A340
{
    Object_00000001410F4E20 tObject;        // 0x00
    char unk0x24[0x30 - 0x24];
    void* pTail;                            // 0x30
};
struct Callable_14111A340
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14111A340 tBound;                 // 0x10
};

__forceinline void CopyBound_14111A340(Bound_14111A340* pTo, const Bound_14111A340* pFrom)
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

// Copies the callable into pWhere: the context, then the bound object (starting empty) and tail pointer.
// 0x000000014111A340
Callable_14111A340* sub_000000014111A340(const Callable_14111A340* pThis, Callable_14111A340* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_14111A340(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BF760;
    return pWhere;
}
