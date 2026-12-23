struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* operator new(unsigned long long, void* p) { return p; }
struct Buffer_00000001415BA610
{
    void* pMemory;
    void* pEnd;
    unsigned long long nState;
};
extern Buffer_00000001415BA610 g_0000000141EBD650;   // 0x0000000141EBD650

// 0x00000001415DB330
void sub_00000001415DB330()
{
    if ((int)g_0000000141EBD650.nState == 3 && g_0000000141EBD650.pMemory)
        sub_0000000140BB4BD0()->Free(g_0000000141EBD650.pMemory);
    new (&g_0000000141EBD650) Buffer_00000001415BA610();
}
