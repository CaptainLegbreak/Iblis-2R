// The virtual copy of a callable whose capture is one object and one pointer: the object starts empty and is then
// copied from the source's, then the pointer is copied.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_0000000141790910[];   // 0x0000000141790910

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

struct Bound_0000000140C6BE70
{
    Object_00000001410F4E20 tObject;   // 0x00
    void* pExtra;   // 0x28

    void CopyFrom(const Bound_0000000140C6BE70& other)
    {
        tObject.pVtbl = g_00000001417CBF80;
        tObject.pFirst = 0;
        tObject.pSecond = 0;
        tObject.pThird = 0;
        tObject.nCount = 0;
        sub_00000001411765B0(&tObject, &other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_0000000140C6BE70
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_0000000140C6BE70 tBound;   // 0x08
};

// 0x0000000140C6BE70
Callable_0000000140C6BE70* sub_0000000140C6BE70(const Callable_0000000140C6BE70* pThis, Callable_0000000140C6BE70* pWhere)
{
    const Bound_0000000140C6BE70* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_0000000141790910;
    return pWhere;
}
