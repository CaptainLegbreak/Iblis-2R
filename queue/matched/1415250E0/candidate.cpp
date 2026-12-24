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
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430

// 0x00000001415250E0
void sub_00000001415250E0()
{
    g_0000000141D26430.nState = 0;
    sub_0000000140B4D8E0(&g_0000000141D26430);
    if (g_0000000141D26430.pMemory != nullptr)
    {
        g_0000000141D26430.pAllocator->Free(g_0000000141D26430.pMemory);
        g_0000000141D26430.pMemory = nullptr;
    }
    g_0000000141D26430.nCount = 0;
}
