struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3C88[];   // 0x00000001416A3C88

struct Callable_140BF1E00
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    char bFlag;                             // 0x10
    char unk0x11[7];
    unsigned long long aFirst[5];           // 0x18  string: data 0x18, length 0x20
    unsigned long long aSecond[5];          // 0x40  string: data 0x40, length 0x48
    void* pExtra;                           // 0x68
};

// Copies the callable into pWhere: the context, a flag byte, two strings and a pointer.
// 0x0000000140BF1E00
Callable_140BF1E00* sub_0000000140BF1E00(const Callable_140BF1E00* pThis, Callable_140BF1E00* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDB0((String_1400357E0*)pWhere->aFirst, (const char*)((const void*)pThis->aFirst[0]), pThis->aFirst[1]);
    sub_000000014005CDB0((String_1400357E0*)pWhere->aSecond, (const char*)((const void*)pThis->aSecond[0]), pThis->aSecond[1]);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001416A3C88;
    return pWhere;
}
