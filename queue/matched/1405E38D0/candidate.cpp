extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_0000000141650100[];   // 0x0000000141650100

struct Capture_1405E38D0
{
    unsigned long long aValues[9];  // 0x00
};

struct Callable_1405E38D0
{
    void** pVtbl;               // 0x00
    Capture_1405E38D0 tCapture; // 0x08
};

// 0x00000001405E38D0
Callable_1405E38D0* sub_00000001405E38D0(const Callable_1405E38D0* pThis, Callable_1405E38D0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    Capture_1405E38D0* pCapture = &pWhere->tCapture;
    *pCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141650100;
    return pWhere;
}
