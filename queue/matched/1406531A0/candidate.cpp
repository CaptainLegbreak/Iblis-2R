extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014173CD70[];   // 0x000000014173CD70

struct Capture_1406531A0
{
    unsigned long long aValues[9];  // 0x00
};

struct Callable_1406531A0
{
    void** pVtbl;               // 0x00
    Capture_1406531A0 tCapture; // 0x08
};

// 0x00000001406531A0
Callable_1406531A0* sub_00000001406531A0(const Callable_1406531A0* pThis, Callable_1406531A0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    Capture_1406531A0* pCapture = &pWhere->tCapture;
    *pCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014173CD70;
    return pWhere;
}
