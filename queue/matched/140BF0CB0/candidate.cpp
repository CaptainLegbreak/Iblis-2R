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
};
#pragma pack(pop)


struct Bound_140BF0CB0
{
    unsigned long long nId;                 // 0x00
    char bFlag;                             // 0x08
    char unk0x09[7];
    Message_00000001410F2100 tObject;        // 0x10
    char unk0x34[0x38 - 0x34];
    void* pTail;                            // 0x38
};
struct Event140BF0CB0
{
    void** pVTable;                         // 0x00
    Bound_140BF0CB0 tBound;                 // 0x08
};

__forceinline void CopyBound_140BF0CB0(Bound_140BF0CB0* pTo, const Bound_140BF0CB0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->bFlag = pFrom->bFlag;
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pFrom->tObject));
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the id, a flag byte, the object (starting empty) and a pointer, then sets the final vtable.
// 0x0000000140BF0CB0
Event140BF0CB0* sub_0000000140BF0CB0(Event140BF0CB0* pEvent, const Bound_140BF0CB0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_140BF0CB0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416A3C28;
    return pEvent;
}
