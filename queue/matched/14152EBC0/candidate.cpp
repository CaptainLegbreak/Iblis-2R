// Frees a global buffer through the global allocator object unless its capacity marks it as not owned,
// then clears the pointer.
struct GlobalAllocator_14152EBC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
extern long long g_0000000141D63248;   // 0x0000000141D63248
struct Element_14092CEC0;
extern Element_14092CEC0* g_0000000141D63238;   // 0x0000000141D63238

// 0x000000014152EBC0
void sub_000000014152EBC0()
{
    if (g_0000000141D63248 < 0)
        return;
    if ((void*)g_0000000141D63238)
        reinterpret_cast<GlobalAllocator_14152EBC0*>(&g_0000000141C1DCD0)->Free((void*)g_0000000141D63238);
    g_0000000141D63238 = (Element_14092CEC0*)nullptr;
}
