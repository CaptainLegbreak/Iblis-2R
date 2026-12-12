// Move-constructs the object into pOut: base vtable (0x141717B20), take the pointer and clear it in the source,
// then the derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_000000014173C658[];   // 0x000000014173C658

struct sub_000000014063F460Obj { const void* const* pVTable; void* pData; };

// 0x000000014063F460
sub_000000014063F460Obj* sub_000000014063F460(sub_000000014063F460Obj* pThis, sub_000000014063F460Obj* pOut)
{
    pOut->pVTable = g_0000000141717B20;
    pOut->pData = pThis->pData;
    pThis->pData = nullptr;
    pOut->pVTable = g_000000014173C658;
    return pOut;
}
