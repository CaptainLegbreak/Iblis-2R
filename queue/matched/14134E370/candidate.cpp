extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA1E0[];   // 0x00000001417FA1E0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Callable_14134E370
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    unsigned long long aText[5];            // 0x18  string: data 0x18, length 0x20
    int nArg;                               // 0x40
    char unk0x44[0x48 - 0x44];
    unsigned long long nValue;              // 0x48
};

// Copies the callable into pWhere: the two pointers, the text, the int and the value.
// 0x000000014134E370
Callable_14134E370* sub_000000014134E370(const Callable_14134E370* pThis, Callable_14134E370* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    sub_000000014005CDA0(pWhere->aText, (const void*)pThis->aText[0], pThis->aText[1]);
    pWhere->nArg = pThis->nArg;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001417FA1E0;
    return pWhere;
}
