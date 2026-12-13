struct Allocator_1415BD900
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* pMemory);
};

struct Container_1415BD900
{
    Allocator_1415BD900* pAllocator;   // 0x00
    char pad_0008[0x70];            // 0x08
    void* pData;                    // 0x78
    char pad_0080[0x4];             // 0x80
    int nCount;                     // 0x84
    char pad_0088[0xc];             // 0x88
    int nState;                     // 0x94
};

extern Container_1415BD900 g_0000000141E53040;   // 0x0000000141E53040

void sub_0000000140BC7C80(Container_1415BD900* pContainer);   // 0x0000000140BC7C80

// 0x00000001415BD900
void sub_00000001415BD900()
{
    g_0000000141E53040.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E53040);
    if (g_0000000141E53040.pData)
    {
        g_0000000141E53040.pAllocator->Free(g_0000000141E53040.pData);
        g_0000000141E53040.pData = nullptr;
    }
    g_0000000141E53040.nCount = 0;
}
