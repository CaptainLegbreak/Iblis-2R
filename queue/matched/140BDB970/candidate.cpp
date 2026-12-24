struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1410B91F0
{
    void* aData[0x10 / 8];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A2AD8[];   // 0x00000001416A2AD8

struct Bound_140BDB970
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    Payload_1410B91F0 tPayload28;           // 0x28
};
struct Event140BDB970
{
    void** pVTable;                         // 0x00
    Bound_140BDB970 tBound;                     // 0x08
};

__forceinline void CopyBound_140BDB970(Bound_140BDB970* pTo, const Bound_140BDB970* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    new (&pTo->tPayload28) Payload_1410B91F0(pFrom->tPayload28);
}

// Copies the callable into pWhere: the text and the payload through its copy helper, then sets the final vtable.
// 0x0000000140BDB970
Event140BDB970* sub_0000000140BDB970(const Event140BDB970* pThis, Event140BDB970* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BDB970(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416A2AD8;
    return pWhere;
}
