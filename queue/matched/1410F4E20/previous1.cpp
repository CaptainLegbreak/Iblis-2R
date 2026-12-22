// The virtual copy of a callable whose capture is one object: the object starts empty and is then copied from the source's.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417BD810[];   // 0x00000001417BD810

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

struct Callable_00000001410F4E20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Object_00000001410F4E20 tObject;   // 0x08
};

// 0x00000001410F4E20
Callable_00000001410F4E20* sub_00000001410F4E20(const Callable_00000001410F4E20* pThis, Callable_00000001410F4E20* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    Object_00000001410F4E20* pObject = &pWhere->tObject;
    pObject->pVtbl = g_00000001417CBF80;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    sub_00000001411765B0(pObject, &pThis->tObject);
    pWhere->pVtbl = g_00000001417BD810;
    return pWhere;
}
