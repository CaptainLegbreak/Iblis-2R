// Copy-constructs the callable into pWhere: base vtable (0x14162B7F8), the id, the body (0x14112ECB0), the data
// (0x14005CDB0 from its pointer and size) and the last capture by its own copy constructor, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0990[];   // 0x00000001416D0990

struct sub_000000014112ECB0_Msg;
sub_000000014112ECB0_Msg* sub_000000014112ECB0(sub_000000014112ECB0_Msg* m, const sub_000000014112ECB0_Msg* pFrom);   // 0x000000014112ECB0
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Callable_141077290
{
    void** pVtbl;                           // 0x00
    unsigned long long nId;                 // 0x08
    char tBody[0x38];                       // 0x10
    const void* pData;                      // 0x48
    unsigned long long nSize;               // 0x50
    char _unk0x58[0x18];                    // 0x58
    Payload_1412F4B00 tTail;                // 0x70
};

// 0x0000000141077290
Callable_141077290* sub_0000000141077290(const Callable_141077290* pThis, Callable_141077290* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    sub_000000014112ECB0((sub_000000014112ECB0_Msg*)pWhere->tBody, (const sub_000000014112ECB0_Msg*)pThis->tBody);
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    new (&pWhere->tTail) Payload_1412F4B00(pThis->tTail);
    pWhere->pVtbl = g_00000001416D0990;
    return pWhere;
}
