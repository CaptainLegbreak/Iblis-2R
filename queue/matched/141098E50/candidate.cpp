struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141098E50;
typedef void (*Handler_141098E50)(void* pTarget, Value_141098E50* pValue);

struct Value_141098E50
{
    unsigned long long nKind;   // 0x00
    void* pA;   // 0x08
    void* pB;   // 0x10
    void* pC;   // 0x18
    void* pD;   // 0x20
};

struct Callable_141098E50
{
    void** pVtbl;                  // 0x00
    Handler_141098E50 pfnHandler;  // 0x08
    Value_141098E50 tValue;        // 0x10
    void* pTarget;                 // 0x38
};

// Invokes the bound handler with a copy of the stored value.
// 0x0000000141098E50
void sub_0000000141098E50(Callable_141098E50* pThis)
{
    void* pTarget = pThis->pTarget;
    Handler_141098E50 pfnHandler = pThis->pfnHandler;
    Value_141098E50 tValue;
    tValue.nKind = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)&tValue.nKind, (Storage_14006E5A0*)&pThis->tValue.nKind);
    pfnHandler(pTarget, &tValue);
}
