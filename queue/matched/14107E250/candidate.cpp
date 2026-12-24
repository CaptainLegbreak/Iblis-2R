struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0F68[];   // 0x00000001416D0F68

struct Bound_14107E250
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    void* p28;                              // 0x28
};
struct Event14107E250
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14107E250 tBound;                     // 0x10
};

__forceinline void CopyBound_14107E250(Bound_14107E250* pTo, const Bound_14107E250* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    pTo->p28 = pFrom->p28;
}

// Copies the callable into pWhere: the id, the text and a value, then sets the final vtable.
// 0x000000014107E250
Event14107E250* sub_000000014107E250(const Event14107E250* pThis, Event14107E250* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_14107E250(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D0F68;
    return pWhere;
}
