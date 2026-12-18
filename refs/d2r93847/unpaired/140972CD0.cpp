// Frees a block through the hook 0x1434B6DD8 when one is installed, else through the Fog allocator. Written from the
// disassembly.

struct DamageAllocator
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Free(void* pMemory);
};

typedef void (*sub_0000000140972CD0_Free)(void* pMemory);
extern sub_0000000140972CD0_Free g_00000001434B6DD8;   // 0x00000001434B6DD8
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x0000000140972CD0
void sub_0000000140972CD0(void* pMemory)
{
    if (g_00000001434B6DD8)
        g_00000001434B6DD8(pMemory);
    else
        FOG_GetAllocator()->Free(pMemory);
}
