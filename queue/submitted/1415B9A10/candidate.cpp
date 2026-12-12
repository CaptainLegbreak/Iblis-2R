extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct OwnedBuffer
{
    void* pData;            // 0x00
    unsigned long long nSize;   // 0x08
    int nState;             // 0x10
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern OwnedBuffer g_0000000141E29F20;   // 0x0000000141E29F20

// 0x00000001415B9A10
void sub_00000001415B9A10()
{
    if (g_0000000141E29F20.nState == 3 && g_0000000141E29F20.pData)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141E29F20.pData);
    }
    memset(&g_0000000141E29F20, 0, sizeof(g_0000000141E29F20));
}
