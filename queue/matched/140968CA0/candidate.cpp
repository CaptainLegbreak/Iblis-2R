struct Allocator_140968CA0 { void* p0; void* p8; void (*pfnFree)(Allocator_140968CA0* pAllocator, void* pMemory); };
struct Owner_140968CA0 { char unk0x00[0x98]; Allocator_140968CA0* pAllocator; };
struct Buffer_140968CA0 { Owner_140968CA0* pOwner; char unk0x08[0x10]; int nSize; int unk0x1C; void* pData; };
// 0x0000000140968CA0
void sub_0000000140968CA0(Buffer_140968CA0* pBuffer)
{
    Allocator_140968CA0* pAllocator = pBuffer->pOwner->pAllocator;
    if (pBuffer->pData)
        pAllocator->pfnFree(pAllocator, pBuffer->pData);
    pBuffer->pData = nullptr;
    pBuffer->nSize = 0;
}
