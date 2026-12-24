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
extern void* g_00000001416A2458[];   // 0x00000001416A2458

struct Bound_140BC8C80
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    Payload_1412F4B00 tPayload;             // 0x28
};
struct Event140BC8C80
{
    void** pVTable;                         // 0x00
    Bound_140BC8C80 tBound;                     // 0x08
};

__forceinline void CopyBound_140BC8C80(Bound_140BC8C80* pTo, const Bound_140BC8C80* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
}

// Copies the callable into pWhere: the text and the payload through its copy helper, then sets the final vtable.
// 0x0000000140BC8C80
Event140BC8C80* sub_0000000140BC8C80(const Event140BC8C80* pThis, Event140BC8C80* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BC8C80(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416A2458;
    return pWhere;
}
