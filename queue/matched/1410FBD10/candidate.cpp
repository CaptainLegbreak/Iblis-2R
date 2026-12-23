// The virtual copy of a callable whose captures are a pointer, an object copied with 0x1411B1B10, a string from its
// data and size, and a payload: base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDFD0[];   // 0x00000001417BDFD0
struct Message_00000001411B22B0
{
    Message_00000001411B22B0(const Message_00000001411B22B0& from);   // 0x00000001411B1B10
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_00000001410FBD10
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char pad10[0x18];
};

struct Callable_00000001410FBD10
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    unsigned char tFirst[0x30];             // 0x10
    Text_00000001410FBD10 tText;                // 0x40
    Payload_1413832F0 tPayload;             // 0x68
};

// 0x00000001410FBD10
Callable_00000001410FBD10* sub_00000001410FBD10(const Callable_00000001410FBD10* pThis, Callable_00000001410FBD10* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    new (pWhere->tFirst) Message_00000001411B22B0(*(const Message_00000001411B22B0*)pThis->tFirst);
    sub_000000014005CDA0((String_140035890*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->pVtbl = g_00000001417BDFD0;
    return pWhere;
}
