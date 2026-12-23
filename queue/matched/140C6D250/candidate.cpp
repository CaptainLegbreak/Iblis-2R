struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791230[];   // 0x0000000141791230

struct Callable_140C6D250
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
// 0x0000000140C6D250
Callable_140C6D250* sub_0000000140C6D250(const Callable_140C6D250* pThis, Callable_140C6D250* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDA0((String_140035890*)pWhere->aFirst, (const char*)((const void*)pThis->aFirst[0]), pThis->aFirst[1]);
    sub_000000014005CDA0((String_140035890*)pWhere->aSecond, (const char*)((const void*)pThis->aSecond[0]), pThis->aSecond[1]);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_0000000141791230;
    return pWhere;
}
