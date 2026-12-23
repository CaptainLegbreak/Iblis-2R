struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790850[];   // 0x0000000141790850

struct Bound_140C6B370
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long aThird[5];           // 0x50  string: data 0x50, length 0x58
    Payload_1413832F0 tPayload;             // 0x78
};
struct Callable_140C6B370
{
    void** pVtbl;                           // 0x00
    Bound_140C6B370 tBound;                 // 0x08
};

__forceinline void CopyBound_140C6B370(Bound_140C6B370* pTo, const Bound_140C6B370* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    sub_000000014005CDA0((String_140035890*)pTo->aThird, (const char*)((const void*)pFrom->aThird[0]), pFrom->aThird[1]);
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
}

// Copies the callable into pWhere: three texts and the payload.
// 0x0000000140C6B370
Callable_140C6B370* sub_0000000140C6B370(const Callable_140C6B370* pThis, Callable_140C6B370* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_140C6B370(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_0000000141790850;
    return pWhere;
}
