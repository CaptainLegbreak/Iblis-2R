// Frees the global block 0x142A969B0 through the Fog allocator and clears it. Written from the disassembly.

struct DamageAllocator
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Free(void* pMemory);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
extern void* g_0000000142A969B0;   // 0x0000000142A969B0

// 0x00000001401E9400
void sub_00000001401E9400()
{
    if (g_0000000142A969B0)
    {
        FOG_GetAllocator()->Free(g_0000000142A969B0);
        g_0000000142A969B0 = nullptr;
    }
}
