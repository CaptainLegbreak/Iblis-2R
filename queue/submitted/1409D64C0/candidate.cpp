struct Allocator_1409D64C0
{
    char _unk0x00[0x10];
    void (*pfnFree)(Allocator_1409D64C0* pThis, void* pMemory);   // 0x10
};
struct Context_1409D64C0 { char _unk0x00[0x98]; Allocator_1409D64C0* pAllocator; };
struct State_1409D64C0 { char _unk0x00[0x8]; unsigned int nFlags; };

struct Object_1409D64C0
{
    void* p00;
    Context_1409D64C0* pContext;   // 0x08
    char _unk0x10[0x68];
    void* pBuffer;                 // 0x78
    char _unk0x80[0x70];
    State_1409D64C0* pState;       // 0xF0
};

// 0x00000001409D64C0
void sub_00000001409D64C0(Object_1409D64C0* pThis)
{
    if (pThis->pState && (pThis->pState->nFlags & 1))
    {
        Allocator_1409D64C0* pAllocator = pThis->pContext->pAllocator;
        if (pThis->pBuffer)
            pAllocator->pfnFree(pAllocator, pThis->pBuffer);
        pThis->pBuffer = nullptr;
        pThis->pState->nFlags &= ~1u;
    }
    else
        pThis->pBuffer = nullptr;
}
