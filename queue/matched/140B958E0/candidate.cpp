struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F378[];   // 0x000000014169F378

struct Bound_140B958E0
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    unsigned long long aText[5];            // 0x28  string: data 0x00, length 0x08
};
struct Event140B958E0
{
    void** pVTable;                         // 0x00
    Bound_140B958E0 tBound;                     // 0x08
};

__forceinline void CopyBound_140B958E0(Bound_140B958E0* pTo, const Bound_140B958E0* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the payload through its copy helper and the text, then sets the final vtable.
// 0x0000000140B958E0
Event140B958E0* sub_0000000140B958E0(const Event140B958E0* pThis, Event140B958E0* pWhere)
{
    const Bound_140B958E0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140B958E0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014169F378;
    return pWhere;
}
