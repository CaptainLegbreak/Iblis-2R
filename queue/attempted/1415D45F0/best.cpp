struct Allocator_1415D45F0
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* pMemory);
};

struct Container_1415D45F0
{
    Allocator_1415D45F0* pAllocator;   // 0x00
    char pad_0008[0x70];            // 0x08
    void* pData;                    // 0x78
    char pad_0080[0x4];             // 0x80
    int nCount;                     // 0x84
    char pad_0088[0xc];             // 0x88
    int nState;                     // 0x94
};

extern Container_1415D45F0 g_0000000141EAAF40;   // 0x0000000141EAAF40

void sub_0000000140BC7C80(Container_1415D45F0* pContainer);   // 0x0000000140BC7C80

// 0x00000001415D45F0
void sub_00000001415D45F0()
{
    g_0000000141EAAF40.nState = 0;
    sub_0000000140BC7C80(&g_0000000141EAAF40);
    if (g_0000000141EAAF40.pData)
    {
        g_0000000141EAAF40.pAllocator->Free(g_0000000141EAAF40.pData);
        g_0000000141EAAF40.pData = nullptr;
    }
    g_0000000141EAAF40.nCount = 0;
}
