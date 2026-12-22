// The virtual copy of a callable whose capture is a pointer, one object and one pointer: the object starts empty
// and is then copied from the source's.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BF3A0[];   // 0x00000001417BF3A0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** volatile pVtable;   // volatile stands in for the compiler-written vptr store
    void* pData;   // 0x08
    int nFlags;   // 0x10
    int nSize;   // 0x14
    int nCapacity;   // 0x18
    char unk0x1C[0x28 - 0x1C];
};


struct Bound_000000014111B830
{
    Value_1410F4EE0 tObject;   // 0x00
    void* pExtra;   // 0x28

    void CopyFrom(const Bound_000000014111B830& other)
    {
        tObject.pVtable = g_00000001417CBD98;
        tObject.pData = 0;
        tObject.nSize = 0;
        tObject.nCapacity = 0;
        tObject.nFlags = 0;
        tObject.MergeFrom(&other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_000000014111B830
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pFirst;   // 0x08
    Bound_000000014111B830 tBound;   // 0x10
};

// 0x000000014111B830
Callable_000000014111B830* sub_000000014111B830(const Callable_000000014111B830* pThis, Callable_000000014111B830* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->tBound.CopyFrom(pThis->tBound);
    pWhere->pVtbl = g_00000001417BF3A0;
    return pWhere;
}
