struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct OptionalString_14007E540;
extern OptionalString_14007E540 g_0000000141D265B0;   // 0x0000000141D265B0
extern long long g_0000000141D265C0;   // 0x0000000141D265C0
extern bool g_0000000141D266C8;   // 0x0000000141D266C8

// 0x0000000141525510
void sub_0000000141525510()
{
    if (g_0000000141D266C8 && g_0000000141D265C0 >= 0)
    {
        void* pMemory = (*(void**)&g_0000000141D265B0);
        sub_0000000140B3AC60()->Free(pMemory);
    }
    g_0000000141D266C8 = false;
}
