struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE4E8[];   // 0x00000001417BE4E8

struct Bound_141102610
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    void* p28;                              // 0x28
};
struct Event141102610
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141102610 tBound;                     // 0x10
};

__forceinline void CopyBound_141102610(Bound_141102610* pTo, const Bound_141102610* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    pTo->p28 = pFrom->p28;
}

// Copies the callable into pWhere: the id, the text and a value, then sets the final vtable.
// 0x0000000141102610
Event141102610* sub_0000000141102610(const Event141102610* pThis, Event141102610* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_141102610(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BE4E8;
    return pWhere;
}
