extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790820[];   // 0x0000000141790820
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Text_140C6B750
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    char aPad10[0x18];
};

struct Bound_140C6B750
{
    Text_140C6B750 tFirst;                 // 0x00
    Text_140C6B750 tSecond;                // 0x28
    Payload_1413832F0 tPayload;     // 0x50

    void CopyFrom(const Bound_140C6B750& other)
    {
        sub_000000014005CDA0((String_140035890*)&tFirst, (const char*)other.tFirst.pData, other.tFirst.nSize);
        sub_000000014005CDA0((String_140035890*)&tSecond, (const char*)other.tSecond.pData, other.tSecond.nSize);
        new (&tPayload) Payload_1413832F0(other.tPayload);
    }
};

struct Callable_140C6B750
{
    void** pVtbl;                   // 0x00
    Bound_140C6B750 tBound;                // 0x08
};

// Copies the callable (two strings and a payload) into the given storage.
// 0x140C6B750
Callable_140C6B750* sub_0000000140C6B750(const Callable_140C6B750* pThis, Callable_140C6B750* pWhere)
{
    const Bound_140C6B750* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_0000000141790820;
    return pWhere;
}
