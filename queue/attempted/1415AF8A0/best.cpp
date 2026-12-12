// Frees a global buffer through the allocator unless its capacity marks it as not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_000000014199E6740;   // 0x000000014199E6740
extern void* g_000000014199E6730;   // 0x000000014199E6730

// 0x00000001415AF8A0
void sub_00000001415AF8A0()
{
    if (g_000000014199E6740 < 0)
        return;
    void* pMemory = g_000000014199E6730;
    return sub_0000000140BB4BD0()->Free(pMemory);
}
