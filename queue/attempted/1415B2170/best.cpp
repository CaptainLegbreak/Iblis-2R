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
extern long long g_00000001419ECF88;   // 0x00000001419ECF88
extern void* g_00000001419ECF78;   // 0x00000001419ECF78

// 0x00000001415B2170
void sub_00000001415B2170()
{
    if (g_00000001419ECF88 < 0)
        return;
    void* pMemory = g_00000001419ECF78;
    return sub_0000000140BB4BD0()->Free(pMemory);
}
