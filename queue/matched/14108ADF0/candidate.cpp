extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D13B0[];   // 0x00000001416D13B0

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


struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_14108ADF0
{
    unsigned long long nId;                 // 0x00
    Message_00000001410F2100 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    Payload_1410B91F0 tPayload;             // 0x30
};
struct Event14108ADF0
{
    void** pVTable;                         // 0x00
    Bound_14108ADF0 tBound;                 // 0x08
};

__forceinline void CopyBound_14108ADF0(Bound_14108ADF0* pTo, const Bound_14108ADF0* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pFrom->tObject));
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the object (starting empty) and the payload, then sets the final vtable.
// 0x000000014108ADF0
Event14108ADF0* sub_000000014108ADF0(Event14108ADF0* pEvent, const Bound_14108ADF0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_14108ADF0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D13B0;
    return pEvent;
}
