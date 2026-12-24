// The virtual copy of a callable whose capture is a pointer, a flag, one object and one pointer: the object starts
// empty and is then copied from the source's.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416A3C28[];   // 0x00000001416A3C28

#pragma pack(push, 4)
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C

    void CopyConstruct(const Message_00000001410F2100& other);
};
#pragma pack(pop)


inline void Message_00000001410F2100::CopyConstruct(const Message_00000001410F2100& other)
{
    pVtbl = g_00000001416DE220;
    pFirst = 0;
    pSecond = 0;
    pThird = 0;
    nCount = 0;
    this->MergeFrom(*(const Message_00000001410F2100*)(&other));
}

struct Bound_0000000140BF0710
{
    void* pFirst;   // 0x00
    bool bFlag;   // 0x08
    char pad09[0x10 - 0x09];
    Message_00000001410F2100 tObject;   // 0x10
    void* pExtra;   // 0x38

    void CopyFrom(const Bound_0000000140BF0710& other)
    {
        pFirst = other.pFirst;
        bFlag = other.bFlag;
        tObject.CopyConstruct(other.tObject);
        pExtra = other.pExtra;
    }
};

struct Callable_0000000140BF0710
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_0000000140BF0710 tBound;   // 0x08
};

// 0x0000000140BF0710
Callable_0000000140BF0710* sub_0000000140BF0710(const Callable_0000000140BF0710* pThis, Callable_0000000140BF0710* pWhere)
{
    const Bound_0000000140BF0710* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_00000001416A3C28;
    return pWhere;
}
