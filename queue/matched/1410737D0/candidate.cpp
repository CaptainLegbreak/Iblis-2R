// The virtual copy of a callable whose capture is a pointer, one object and one pointer: the object starts empty
// and is then copied from the source's.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern void* g_00000001416D05D0[];   // 0x00000001416D05D0

struct Value_1410737D0
{
    void MergeFrom(const Value_1410737D0* pOther);   // 0x000000014119FAD0

    void** volatile pVtable;   // volatile stands in for the compiler-written vptr store
    void* pData;   // 0x08
    int nFlags;   // 0x10
    int nSize;   // 0x14
    int nCapacity;   // 0x18
    int n1C;   // 0x1C
    unsigned int nMagic;   // 0x20
    char unk0x24[0x38 - 0x24];
};


struct Bound_00000001410737D0
{
    Value_1410737D0 tObject;   // 0x00
    void* pExtra;   // 0x38

    void CopyFrom(const Bound_00000001410737D0& other)
    {
        tObject.nMagic = 0x656E5553;
        tObject.pVtable = g_00000001416F3A18;
        tObject.pData = 0;
        tObject.nSize = 0;
        tObject.nCapacity = 0;
        tObject.n1C = 0;
        tObject.nFlags = 0;
        tObject.MergeFrom(&other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_00000001410737D0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pFirst;   // 0x08
    Bound_00000001410737D0 tBound;   // 0x10
};

// 0x00000001410737D0
Callable_00000001410737D0* sub_00000001410737D0(const Callable_00000001410737D0* pThis, Callable_00000001410737D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pThis->pFirst;
    pWhere->tBound.CopyFrom(pThis->tBound);
    pWhere->pVtbl = g_00000001416D05D0;
    return pWhere;
}
