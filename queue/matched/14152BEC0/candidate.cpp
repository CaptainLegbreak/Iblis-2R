struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* operator new(unsigned long long, void* p) { return p; }
struct Buffer_000000014152BEC0
{
    void* pMemory;
    void* pEnd;
    unsigned long long nState;
};
extern Buffer_000000014152BEC0 g_0000000141D5BCD0;   // 0x0000000141D5BCD0

// 0x000000014152BEC0
void sub_000000014152BEC0()
{
    if ((int)g_0000000141D5BCD0.nState == 3 && g_0000000141D5BCD0.pMemory)
        sub_0000000140B3AC60()->Free(g_0000000141D5BCD0.pMemory);
    new (&g_0000000141D5BCD0) Buffer_000000014152BEC0();
}
