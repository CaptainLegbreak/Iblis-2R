struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
struct Member_14007E1A0
{
    void* aData[6];

    Member_14007E1A0(const Member_14007E1A0& other);   // 0x000000014007E1A0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CDA0[];   // 0x000000014162CDA0

struct Bound_14007EF20
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bFirst;                            // 0x28
    bool bSecond;                           // 0x29
    bool bThird;                            // 0x2A
    Member_14007E1A0 tMember;               // 0x30
    int nValue;                             // 0x60
    bool bFourth;                           // 0x64
    unsigned long long nTail;               // 0x68
    Payload_1412F4B00 tPayload;             // 0x70
};
struct Callable_14007EF20
{
    void** pVtbl;                           // 0x00
    Bound_14007EF20 tBound;                 // 0x08
};

__forceinline void CopyBound_14007EF20(Bound_14007EF20* pTo, const Bound_14007EF20* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
    pTo->bThird = pFrom->bThird;
    new (&pTo->tMember) Member_14007E1A0(pFrom->tMember);
    pTo->nValue = pFrom->nValue;
    pTo->bFourth = pFrom->bFourth;
    pTo->nTail = pFrom->nTail;
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
}

// Copies the callable into pWhere: a text, three flags, the member, a value, a flag, a tail value and the payload.
// 0x000000014007EF20
Callable_14007EF20* sub_000000014007EF20(const Callable_14007EF20* pThis, Callable_14007EF20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_14007EF20(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_000000014162CDA0;
    return pWhere;
}
