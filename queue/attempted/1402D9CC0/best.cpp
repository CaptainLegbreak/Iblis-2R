struct VbTable_1402D9CC0
{
    int nSelf;          // 0x00
    int nVirtualBase;   // 0x04: offset of the virtual base from this vbtable pointer
};

struct Stream_1402D9CC0
{
    VbTable_1402D9CC0* pInVbTable;      // 0x00
    char pad08[0x10 - 0x08];
    VbTable_1402D9CC0* pOutVbTable;     // 0x10
    char tBuffer[0x80 - 0x18];          // 0x18
    const void* pBaseVtbl;              // 0x80
};

extern const char g_0000000141645A58[];   // 0x0000000141645A58
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_00000001416459C8[];   // 0x00000001416459C8
extern const char g_0000000141645A60[];   // 0x0000000141645A60
void sub_00000001402DD0C0(void* pObject);   // 0x00000001402DD0C0

// Destructor of a stream with a virtual base (compiler-made in the original): destroys the buffer member,
// then steps the virtual base's vtable back through the bases.
// 0x00000001402D9CC0
void sub_00000001402D9CC0(Stream_1402D9CC0* pThis)
{
    sub_00000001402DD0C0(pThis->tBuffer);
    *(const void**)((char*)pThis + pThis->pInVbTable->nVirtualBase) = g_0000000141645A58;
    *(const void**)((char*)pThis + 0x10 + pThis->pOutVbTable->nVirtualBase) = g_0000000141645B18;
    *(const void**)((char*)pThis + pThis->pInVbTable->nVirtualBase) = g_00000001416459C8;
    pThis->pBaseVtbl = g_0000000141645A60;
}
