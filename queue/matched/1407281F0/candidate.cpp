struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

inline void FreeMemory_1407281F0(void* pMemory)
{
    FreeHook_1406FD790 pfnRelease = g_0000000141E09438;
    if (pfnRelease)
        pfnRelease(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Block_1407281F0
{
    void* pData;                        // 0x00
};

struct Object_1407281F0
{
    void* pBuffer;                      // 0x000
    char _unk0x008[0xC78 - 0x8];
    Block_1407281F0* pBlock;            // 0xC78
};

// Frees the object's buffer and its block (the block's data first).
// 0x00000001407281F0
void sub_00000001407281F0(Object_1407281F0* self)
{
    if (self->pBuffer)
        FreeMemory_1407281F0(self->pBuffer);
    if (self->pBlock)
    {
        FreeMemory_1407281F0(self->pBlock->pData);
        FreeMemory_1407281F0(self->pBlock);
    }
}
