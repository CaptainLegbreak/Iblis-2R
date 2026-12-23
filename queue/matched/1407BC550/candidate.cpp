extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_0000000141753598[];   // 0x0000000141753598
void String_1402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050

struct Callable_1407BC550
{
    const void* pVTable;
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    int nValue;                             // 0x18
    alignas(8) char tObject[8];             // 0x20
};

// Moves the callable into pWhere (base vtable, captures, derived vtable).
// 0x00000001407BC550
Callable_1407BC550* sub_00000001407BC550(Callable_1407BC550* pThis, Callable_1407BC550* pWhere)
{
    pWhere->pVTable = (const char*)g_0000000141717B20;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pWhere->nValue = pThis->nValue;
    String_1402A5050(&pWhere->tObject, &pThis->tObject);
    pWhere->pVTable = g_0000000141753598;
    return pWhere;
}
