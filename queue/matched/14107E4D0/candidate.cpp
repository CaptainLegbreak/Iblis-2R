struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Member_14107A130
{
    char aData[0xA8];

    Member_14107A130(const Member_14107A130& other);   // 0x000000014107A130
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0DA8[];   // 0x00000001416D0DA8

struct Bound_14107E4D0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    Member_14107A130 tMember;               // 0x28
    void* pExtra;                           // 0xD0
};
struct Callable_14107E4D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14107E4D0 tBound;                 // 0x10
};

__forceinline void CopyBound_14107E4D0(Bound_14107E4D0* pTo, const Bound_14107E4D0* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    new (&pTo->tMember) Member_14107A130(pFrom->tMember);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound text, member and pointer.
// 0x000000014107E4D0
Callable_14107E4D0* sub_000000014107E4D0(const Callable_14107E4D0* pThis, Callable_14107E4D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14107E4D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D0DA8;
    return pWhere;
}
