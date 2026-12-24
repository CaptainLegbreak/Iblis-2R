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
extern void* g_00000001416A3A78[];   // 0x00000001416A3A78

struct Bound_140BEFF20
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long aThird[5];           // 0x50  string: data 0x50, length 0x58
    Payload_1412F4B00 tPayload;             // 0x78
};
struct Callable_140BEFF20
{
    void** pVtbl;                           // 0x00
    Bound_140BEFF20 tBound;                 // 0x08
};

__forceinline void CopyBound_140BEFF20(Bound_140BEFF20* pTo, const Bound_140BEFF20* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    sub_000000014005CDB0((String_1400357E0*)pTo->aThird, (const char*)((const void*)pFrom->aThird[0]), pFrom->aThird[1]);
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
}

// Copies the callable into pWhere: three texts and the payload.
// 0x0000000140BEFF20
Callable_140BEFF20* sub_0000000140BEFF20(const Callable_140BEFF20* pThis, Callable_140BEFF20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_140BEFF20(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416A3A78;
    return pWhere;
}
