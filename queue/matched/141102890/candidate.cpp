struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Member_1410FE5D0
{
    char aData[0xA8];

    Member_1410FE5D0(const Member_1410FE5D0& other);   // 0x00000001410FE5D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE3B8[];   // 0x00000001417BE3B8

struct Bound_141102890
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    Member_1410FE5D0 tMember;               // 0x28
    void* pExtra;                           // 0xD0
};
struct Callable_141102890
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141102890 tBound;                 // 0x10
};

__forceinline void CopyBound_141102890(Bound_141102890* pTo, const Bound_141102890* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    new (&pTo->tMember) Member_1410FE5D0(pFrom->tMember);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound text, member and pointer.
// 0x0000000141102890
Callable_141102890* sub_0000000141102890(const Callable_141102890* pThis, Callable_141102890* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_141102890(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BE3B8;
    return pWhere;
}
