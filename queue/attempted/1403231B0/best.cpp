struct VbTable_1403231B0
{
    int nSelf;          // 0x00
    int nVirtualBase;   // 0x04: offset of the virtual base from this vbtable pointer
};

struct Stream_1403231B0
{
    VbTable_1403231B0* pInVbTable;      // 0x00
    char pad08[0x10 - 0x08];
    VbTable_1403231B0* pOutVbTable;     // 0x10
    char tBuffer[0x80 - 0x18];          // 0x18
    const void* pBaseVtbl;              // 0x80
};

extern const char g_00000001417320B8[];   // 0x00000001417320B8
extern const char g_0000000141732110[];   // 0x0000000141732110
extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0
void sub_00000001403265B0(void* pObject);   // 0x00000001403265B0

// Destructor of a stream with a virtual base (compiler-made in the original): destroys the buffer member,
// then steps the virtual base's vtable back through the bases.
// 0x00000001403231B0
void sub_00000001403231B0(Stream_1403231B0* pThis)
{
    sub_00000001403265B0(pThis->tBuffer);
    *(const void**)((char*)pThis + pThis->pInVbTable->nVirtualBase) = g_00000001417320B8;
    *(const void**)((char*)pThis + 0x10 + pThis->pOutVbTable->nVirtualBase) = g_0000000141732110;
    *(const void**)((char*)pThis + pThis->pInVbTable->nVirtualBase) = g_0000000141732030;
    pThis->pBaseVtbl = g_00000001417320E0;
}
