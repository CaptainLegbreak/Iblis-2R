struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
struct Member_14008D810
{
    void* aData[6];

    Member_14008D810(const Member_14008D810& other);   // 0x000000014008D810
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C18[];   // 0x0000000141718C18

struct Bound_14008E9A0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bFirst;                            // 0x28
    bool bSecond;                           // 0x29
    bool bThird;                            // 0x2A
    Member_14008D810 tMember;               // 0x30
    int nValue;                             // 0x60
    bool bFourth;                           // 0x64
    unsigned long long nTail;               // 0x68
    Payload_1413832F0 tPayload;             // 0x70
};
struct Callable_14008E9A0
{
    void** pVtbl;                           // 0x00
    Bound_14008E9A0 tBound;                 // 0x08
};

__forceinline void CopyBound_14008E9A0(Bound_14008E9A0* pTo, const Bound_14008E9A0* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
    pTo->bThird = pFrom->bThird;
    new (&pTo->tMember) Member_14008D810(pFrom->tMember);
    pTo->nValue = pFrom->nValue;
    pTo->bFourth = pFrom->bFourth;
    pTo->nTail = pFrom->nTail;
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
}

// Copies the callable into pWhere: a text, three flags, the member, a value, a flag, a tail value and the payload.
// 0x000000014008E9A0
Callable_14008E9A0* sub_000000014008E9A0(const Callable_14008E9A0* pThis, Callable_14008E9A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14008E9A0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_0000000141718C18;
    return pWhere;
}
