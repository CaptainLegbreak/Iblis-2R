// The virtual copy of a callable whose capture is a pointer, one object and one pointer: the object starts empty
// and is then copied from the source's.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D1C70[];   // 0x00000001416D1C70

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** volatile pVtable;   // volatile stands in for the compiler-written vptr store
    void* pData;   // 0x08
    int nFlags;   // 0x10
    int nSize;   // 0x14
    int nCapacity;   // 0x18
    char unk0x1C[0x28 - 0x1C];
};


struct Bound_0000000141097180
{
    Value_141070BA0 tObject;   // 0x00
    void* pExtra;   // 0x28

    void CopyFrom(const Bound_0000000141097180& other)
    {
        tObject.pVtable = g_00000001416DE3E8;
        tObject.pData = 0;
        tObject.nSize = 0;
        tObject.nCapacity = 0;
        tObject.nFlags = 0;
        tObject.MergeFrom(&other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_0000000141097180
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pFirst;   // 0x08
    Bound_0000000141097180 tBound;   // 0x10
};

// 0x0000000141097180
Callable_0000000141097180* sub_0000000141097180(const Callable_0000000141097180* pThis, Callable_0000000141097180* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pThis->pFirst;
    pWhere->tBound.CopyFrom(pThis->tBound);
    pWhere->pVtbl = g_00000001416D1C70;
    return pWhere;
}
