extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD8D0[];   // 0x00000001417BD8D0

void ValueVector_1410F3B00(void* pTo, const void* pFrom);   // 0x00000001410F3B00
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct sub_00000001410F5320_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;      // 0x10
    unsigned long long aState[4];   // 0x18
    unsigned long long aObject[3];  // 0x38
};

// 0x00000001410F5320
sub_00000001410F5320_Callable* sub_00000001410F5320(const sub_00000001410F5320_Callable* pThis, sub_00000001410F5320_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014008F8C0(pValue, &pThis->nValue);
    ValueVector_1410F3B00(pWhere->aObject, pThis->aObject);
    pWhere->pVtbl = g_00000001417BD8D0;
    return pWhere;
}
