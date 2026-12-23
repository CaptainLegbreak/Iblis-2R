struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE548[];   // 0x00000001417BE548

struct Bound_1411023D0
{
    unsigned long long aText0[5];           // 0x00  string: data 0x00, length 0x08
    char unk0x28[0x30 - 0x28];
    void* p30;                              // 0x30
};
struct Event1411023D0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1411023D0 tBound;                     // 0x10
};

__forceinline void CopyBound_1411023D0(Bound_1411023D0* pTo, const Bound_1411023D0* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText0, (const char*)((const void*)pFrom->aText0[0]), pFrom->aText0[1]);
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the id, the text and a value, then sets the final vtable.
// 0x00000001411023D0
Event1411023D0* sub_00000001411023D0(const Event1411023D0* pThis, Event1411023D0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    pWhere->nId = pThis->nId;
    CopyBound_1411023D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001417BE548;
    return pWhere;
}
