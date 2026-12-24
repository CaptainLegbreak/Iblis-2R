extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const char g_0000000141666A00[];   // 0x0000000141666A00
void String_14025D300(void* pTo, void* pFrom);   // 0x000000014025D300

struct Callable_14074C6E0
{
    const void* pVTable;
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    int nValue;                             // 0x18
    alignas(8) char tObject[8];             // 0x20
};

// Moves the callable into pWhere (base vtable, captures, derived vtable).
// 0x000000014074C6E0
Callable_14074C6E0* sub_000000014074C6E0(Callable_14074C6E0* pThis, Callable_14074C6E0* pWhere)
{
    pWhere->pVTable = (const char*)g_000000014162BCF0;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pWhere->nValue = pThis->nValue;
    String_14025D300(&pWhere->tObject, &pThis->tObject);
    pWhere->pVTable = g_0000000141666A00;
    return pWhere;
}
