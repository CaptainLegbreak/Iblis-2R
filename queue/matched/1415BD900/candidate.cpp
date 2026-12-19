// Ported by tools/clone_port.py from the verified 0x00000001415AEBB0 (sub_00000001415AEBB0): the same code once relocations are masked.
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
extern sub_0000000140BC7BB0_Object g_0000000141E53040;   // 0x0000000141E53040
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x00000001415BD900
void sub_00000001415BD900()
{
    g_0000000141E53040.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E53040);
    if (g_0000000141E53040.pMemory != nullptr)
    {
        g_0000000141E53040.pAllocator->Free(g_0000000141E53040.pMemory);
        g_0000000141E53040.pMemory = nullptr;
    }
    g_0000000141E53040.nCount = 0;
}
