struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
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
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D1380[];   // 0x00000001416D1380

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


struct OptionalValue_14108BA50
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
};

struct Bound_14108BA50
{
    unsigned long long nId;                 // 0x00
    Message_00000001410F2100 tObject;        // 0x08
    char unk0x2C[0x30 - 0x2C];
    unsigned long long aText[5];            // 0x30  string: data 0x30, length 0x38
    OptionalValue_14108BA50 tOptional;      // 0x58
    Payload_1410B91F0 tPayload;             // 0x68
};
struct Event14108BA50
{
    void** pVTable;                         // 0x00
    Bound_14108BA50 tBound;                 // 0x08
};

__forceinline void CopyOptional_14108BA50(OptionalValue_14108BA50* pTo, const OptionalValue_14108BA50* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        pTo->nValue = pFrom->nValue;
}

__forceinline void CopyBound_14108BA50(Bound_14108BA50* pTo, const Bound_14108BA50* pFrom)
{
    pTo->nId = pFrom->nId;
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pFrom->tObject));
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    CopyOptional_14108BA50(&pTo->tOptional, &pFrom->tOptional);
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the object, a text, an optional value and the payload, then sets the final vtable.
// 0x000000014108BA50
Event14108BA50* sub_000000014108BA50(Event14108BA50* pEvent, const Bound_14108BA50* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_14108BA50(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1380;
    return pEvent;
}
