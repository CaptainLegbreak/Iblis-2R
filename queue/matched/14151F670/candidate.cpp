// The compiler's atexit destructor of a global buffer object: resets it and hands its memory back to the allocator.
struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0
extern sub_0000000140B4D810_Object g_0000000141D22820;   // 0x0000000141D22820

// 0x000000014151F670
void sub_000000014151F670()
{
    g_0000000141D22820.nState = 0;
    sub_0000000140B4D8E0(&g_0000000141D22820);
    if (g_0000000141D22820.pMemory)
    {
        g_0000000141D22820.pAllocator->Free(g_0000000141D22820.pMemory);
        g_0000000141D22820.pMemory = nullptr;
    }
    g_0000000141D22820.nCount = 0;
}
