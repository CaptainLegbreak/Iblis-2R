struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
typedef void (*FreeHook_14076D490)(void* pMemory);
extern FreeHook_14076D490 g_0000000141EF86A0;   // 0x0000000141EF86A0

inline void FreeMemory_140797F00(void* pMemory)
{
    FreeHook_14076D490 pfnRelease = g_0000000141EF86A0;
    if (pfnRelease)
        pfnRelease(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Block_140797F00
{
    void* pData;                        // 0x00
};

struct Object_140797F00
{
    void* pBuffer;                      // 0x000
    char _unk0x008[0xC78 - 0x8];
    Block_140797F00* pBlock;            // 0xC78
};

// Frees the object's buffer and its block (the block's data first).
// 0x0000000140797F00
void sub_0000000140797F00(Object_140797F00* self)
{
    if (self->pBuffer)
        FreeMemory_140797F00(self->pBuffer);
    if (self->pBlock)
    {
        FreeMemory_140797F00(self->pBlock->pData);
        FreeMemory_140797F00(self->pBlock);
    }
}
