// Move-constructs the object into pOut: base vtable (0x141717B20), take the pointer and clear it in the source,
// then the derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* g_000000014173C7D0[];   // 0x000000014173C7D0

struct sub_00000001406455F0Obj { const void* const* pVTable; void* pData; };

// 0x00000001406455F0
sub_00000001406455F0Obj* sub_00000001406455F0(sub_00000001406455F0Obj* pThis, sub_00000001406455F0Obj* pOut)
{
    pOut->pVTable = g_0000000141717B20;
    pOut->pData = pThis->pData;
    pThis->pData = nullptr;
    pOut->pVTable = (const void* const*)g_000000014173C7D0;
    return pOut;
}
