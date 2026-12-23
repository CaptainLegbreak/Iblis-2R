struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_14111D580;
typedef void (*Handler_14111D580)(void* pTarget, Value_14111D580* pValue);

struct Value_14111D580
{
    unsigned long long nKind;   // 0x00
    void* pA;   // 0x08
    void* pB;   // 0x10
    void* pC;   // 0x18
    void* pD;   // 0x20
};

struct Callable_14111D580
{
    void** pVtbl;                  // 0x00
    Handler_14111D580 pfnHandler;  // 0x08
    Value_14111D580 tValue;        // 0x10
    void* pTarget;                 // 0x38
};

// Invokes the bound handler with a copy of the stored value.
// 0x000000014111D580
void sub_000000014111D580(Callable_14111D580* pThis)
{
    void* pTarget = pThis->pTarget;
    Handler_14111D580 pfnHandler = pThis->pfnHandler;
    Value_14111D580 tValue;
    tValue.nKind = 1;
    sub_00000001400781C0((Storage_1400781C0*)&tValue.nKind, (Storage_1400781C0*)&pThis->tValue.nKind);
    pfnHandler(pTarget, &tValue);
}
