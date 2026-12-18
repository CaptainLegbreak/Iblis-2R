// Hands the buffer at +0x20 back to the owner's +0x98 object through 0x141048FE0 and clears it with its size at
// +0x18. Written from the disassembly.

struct sub_000000014105B030_Owner
{
    char _unk0x00[0x98];
    void* pAllocator;                                // +0x98
};

struct sub_000000014105B030_Self
{
    sub_000000014105B030_Owner* pOwner;              // +0x00
    char _unk0x08[0x10];
    int nSize;                                       // +0x18
    char _unk0x1C[0x4];
    void* pBuffer;                                   // +0x20
};

void sub_0000000141048FE0(void* pAllocator, void* pBuffer);   // 0x0000000141048FE0

// 0x000000014105B030
void sub_000000014105B030(sub_000000014105B030_Self* pSelf)
{
    sub_0000000141048FE0(pSelf->pOwner->pAllocator, pSelf->pBuffer);
    pSelf->pBuffer = nullptr;
    pSelf->nSize = 0;
}
