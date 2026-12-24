// Move-constructs the object into pOut: base vtable (0x14162BCF0), take the pointer and clear it in the source,
// then the derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* const g_000000014164F298[];   // 0x000000014164F298

struct sub_00000001405CFAF0Obj { const void* const* pVTable; void* pData; };

// 0x00000001405CFAF0
sub_00000001405CFAF0Obj* sub_00000001405CFAF0(sub_00000001405CFAF0Obj* pThis, sub_00000001405CFAF0Obj* pOut)
{
    pOut->pVTable = g_000000014162BCF0;
    pOut->pData = pThis->pData;
    pThis->pData = nullptr;
    pOut->pVTable = g_000000014164F298;
    return pOut;
}
