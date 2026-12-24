// Move-constructs the object into pOut: base vtable (0x14162BCF0), take the pointer and clear it in the source,
// then the derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* g_000000014164FB98[];   // 0x000000014164FB98

struct sub_00000001405D5C80Obj { const void* const* pVTable; void* pData; };

// 0x00000001405D5C80
sub_00000001405D5C80Obj* sub_00000001405D5C80(sub_00000001405D5C80Obj* pThis, sub_00000001405D5C80Obj* pOut)
{
    pOut->pVTable = g_000000014162BCF0;
    pOut->pData = pThis->pData;
    pThis->pData = nullptr;
    pOut->pVTable = (const void* const*)g_000000014164FB98;
    return pOut;
}
