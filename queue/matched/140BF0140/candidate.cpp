extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3C58[];   // 0x00000001416A3C58
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Text_140BF0140
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    char aPad10[0x18];
};

struct Bound_140BF0140
{
    Text_140BF0140 tFirst;                 // 0x00
    Text_140BF0140 tSecond;                // 0x28
    Payload_1412F4B00 tPayload;     // 0x50

    void CopyFrom(const Bound_140BF0140& other)
    {
        sub_000000014005CDB0((String_1400357E0*)&tFirst, (const char*)other.tFirst.pData, other.tFirst.nSize);
        sub_000000014005CDB0((String_1400357E0*)&tSecond, (const char*)other.tSecond.pData, other.tSecond.nSize);
        new (&tPayload) Payload_1412F4B00(other.tPayload);
    }
};

struct Callable_140BF0140
{
    void** pVtbl;                   // 0x00
    Bound_140BF0140 tBound;                // 0x08
};

// Copies the callable (two strings and a payload) into the given storage.
// 0x140BF0140
Callable_140BF0140* sub_0000000140BF0140(const Callable_140BF0140* pThis, Callable_140BF0140* pWhere)
{
    const Bound_140BF0140* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_00000001416A3C58;
    return pWhere;
}
