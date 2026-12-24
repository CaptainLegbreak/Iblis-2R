struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0EA8[];   // 0x00000001416D0EA8

struct Bound_14107E010
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    char unk0x28[0x30 - 0x28];
    void* p30;                              // 0x30
};
struct Event14107E010
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14107E010 tBound;                     // 0x10
};

__forceinline void CopyBound_14107E010(Bound_14107E010* pTo, const Bound_14107E010* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the id, the text and a value, then sets the final vtable.
// 0x000000014107E010
Event14107E010* sub_000000014107E010(const Event14107E010* pThis, Event14107E010* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    CopyBound_14107E010(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416D0EA8;
    return pWhere;
}
