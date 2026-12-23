// 0x00000001410FBF40  lane 2r-djd1
// The virtual copy of a callable: base vtable, captures copied, derived vtable.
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
extern void* g_00000001417BDFA0[];   // 0x00000001417BDFA0
struct Message_00000001411B22B0
{
    Message_00000001411B22B0(const Message_00000001411B22B0& from);   // 0x00000001411B1B10
};

struct Second_1410FBF40
{
    unsigned char aData[0x40];

    Second_1410FBF40(const Second_1410FBF40& other) { new (this) Message_00000001411B22B0(*(const Message_00000001411B22B0*)(&other)); }
};

struct Captures_1410FBF40
{
    Payload_1413832F0 tPayload;             // 0x00
    unsigned char pad10[0x18];
    Second_1410FBF40 tSecond;               // 0x28
    void* pExtra;                           // 0x68

    Captures_1410FBF40(const Captures_1410FBF40& other)
        : tPayload(other.tPayload), tSecond(other.tSecond), pExtra(other.pExtra) {}
};

struct Callable_00000001410FBF40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    Captures_1410FBF40 tCaptures;           // 0x10
};

// 0x00000001410FBF40
Callable_00000001410FBF40* sub_00000001410FBF40(const Callable_00000001410FBF40* pThis, Callable_00000001410FBF40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    new (&pWhere->tCaptures) Captures_1410FBF40(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BDFA0;
    return pWhere;
}
