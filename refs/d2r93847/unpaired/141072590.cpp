// Clears the count at +0x2C and frees the buffer at +0x30 through the allocator at +0x38 (0x141048FE0), clearing it.
// Written from the disassembly.

struct sub_0000000141072590_Object
{
    char _unk0x00[0x2C];
    int nCount;                                      // +0x2C
    void* pBuffer;                                   // +0x30
    void* pAllocator;                                // +0x38
};

void sub_0000000141048FE0(void* pAllocator, void* pBuffer);   // 0x0000000141048FE0

// 0x0000000141072590
void sub_0000000141072590(sub_0000000141072590_Object* pObject)
{
    void* pAllocator = pObject->pAllocator;
    pObject->nCount = 0;
    if (pAllocator && pObject->pBuffer)
    {
        sub_0000000141048FE0(pAllocator, pObject->pBuffer);
        pObject->pBuffer = nullptr;
    }
}
