// The virtual copy of a callable whose captures are a pointer, an object copied with 0x14112E4E0, a string from its
// data and size, and a payload: base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0A20[];   // 0x00000001416D0A20
struct Message_000000014112E820
{
    Message_000000014112E820(const Message_000000014112E820& from);   // 0x000000014112E4E0
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_0000000141077570
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char pad10[0x18];
};

struct Callable_0000000141077570
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    unsigned char tFirst[0x30];             // 0x10
    Text_0000000141077570 tText;                // 0x40
    Payload_1412F4B00 tPayload;             // 0x68
};

// 0x0000000141077570
Callable_0000000141077570* sub_0000000141077570(const Callable_0000000141077570* pThis, Callable_0000000141077570* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    new (pWhere->tFirst) Message_000000014112E820(*(const Message_000000014112E820*)pThis->tFirst);
    sub_000000014005CDB0((String_1400357E0*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416D0A20;
    return pWhere;
}
