// The virtual copy of a callable whose capture is a pointer, a flag, one object and one pointer: the object starts
// empty and is then copied from the source's.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_0000000141790A00[];   // 0x0000000141790A00

#pragma pack(push, 4)
struct Object_00000001410F4E20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C

    void CopyConstruct(const Object_00000001410F4E20& other);
};
#pragma pack(pop)

void sub_00000001411765B0(Object_00000001410F4E20* pThis, const Object_00000001410F4E20* pOther);   // 0x00000001411765B0

inline void Object_00000001410F4E20::CopyConstruct(const Object_00000001410F4E20& other)
{
    pVtbl = g_00000001417CBF80;
    pFirst = 0;
    pSecond = 0;
    pThird = 0;
    nCount = 0;
    sub_00000001411765B0(this, &other);
}

struct Bound_0000000140C6BB60
{
    void* pFirst;   // 0x00
    bool bFlag;   // 0x08
    char pad09[0x10 - 0x09];
    Object_00000001410F4E20 tObject;   // 0x10
    void* pExtra;   // 0x38

    void CopyFrom(const Bound_0000000140C6BB60& other)
    {
        pFirst = other.pFirst;
        bFlag = other.bFlag;
        tObject.CopyConstruct(other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_0000000140C6BB60
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_0000000140C6BB60 tBound;   // 0x08
};

// 0x0000000140C6BB60
Callable_0000000140C6BB60* sub_0000000140C6BB60(const Callable_0000000140C6BB60* pThis, Callable_0000000140C6BB60* pWhere)
{
    const Bound_0000000140C6BB60* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_0000000141790A00;
    return pWhere;
}
