struct Allocator_1409DB8B0 { void* p0; void* p8; void (*pfnFree)(Allocator_1409DB8B0* pAllocator, void* pMemory); };
struct Owner_1409DB8B0 { char unk0x00[0x98]; Allocator_1409DB8B0* pAllocator; };
struct Buffer_1409DB8B0 { Owner_1409DB8B0* pOwner; char unk0x08[0x10]; int nSize; int unk0x1C; void* pData; };
// 0x00000001409DB8B0
void sub_00000001409DB8B0(Buffer_1409DB8B0* pBuffer)
{
    Allocator_1409DB8B0* pAllocator = pBuffer->pOwner->pAllocator;
    if (pBuffer->pData)
        pAllocator->pfnFree(pAllocator, pBuffer->pData);
    pBuffer->pData = nullptr;
    pBuffer->nSize = 0;
}
