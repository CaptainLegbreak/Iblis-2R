// The compiler's atexit destructor of a global buffer object: resets it and hands its memory back to the allocator.
struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80
extern sub_0000000140BC7BB0_Object g_0000000141E119C0;   // 0x0000000141E119C0

// 0x00000001415ADD10
void sub_00000001415ADD10()
{
    g_0000000141E119C0.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E119C0);
    if (g_0000000141E119C0.pMemory)
    {
        g_0000000141E119C0.pAllocator->Free(g_0000000141E119C0.pMemory);
        g_0000000141E119C0.pMemory = nullptr;
    }
    g_0000000141E119C0.nCount = 0;
}
