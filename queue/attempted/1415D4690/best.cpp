struct Allocator_1415D4690
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* pMemory);
};

struct Container_1415D4690
{
    Allocator_1415D4690* pAllocator;   // 0x00
    char pad_0008[0x70];            // 0x08
    void* pData;                    // 0x78
    char pad_0080[0x4];             // 0x80
    int nCount;                     // 0x84
    char pad_0088[0xc];             // 0x88
    int nState;                     // 0x94
};

extern Container_1415D4690 g_0000000141EAAEA0;   // 0x0000000141EAAEA0

void sub_0000000140BC7C80(Container_1415D4690* pContainer);   // 0x0000000140BC7C80

// 0x00000001415D4690
void sub_00000001415D4690()
{
    g_0000000141EAAEA0.nState = 0;
    sub_0000000140BC7C80(&g_0000000141EAAEA0);
    if (g_0000000141EAAEA0.pData)
    {
        g_0000000141EAAEA0.pAllocator->Free(g_0000000141EAAEA0.pData);
        g_0000000141EAAEA0.pData = nullptr;
    }
    g_0000000141EAAEA0.nCount = 0;
}
