// Resets the global state g_0000000141ED23B0: runs 0x1400E3490 on it, takes its size at +0x10 off the running total
// g_0000000141ED238C, frees its buffer at +0x08, then clears the whole 0x1018-byte state.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct State_1400E35C0
{
    void* p00;                                  // 0x00
    void* pBuffer;                              // 0x08
    unsigned int nSize;                         // 0x10
    char aData[0x1018 - 0x14];
};

extern State_1400E35C0 g_0000000141ED23B0;   // 0x0000000141ED23B0
extern unsigned int g_0000000141ED238C;   // 0x0000000141ED238C
void sub_00000001400E3490(State_1400E35C0* pState);   // 0x00000001400E3490

// 0x00000001400E35C0
void sub_00000001400E35C0()
{
    sub_00000001400E3490(&g_0000000141ED23B0);
    g_0000000141ED238C -= g_0000000141ED23B0.nSize;
    if (g_0000000141ED23B0.pBuffer)
        sub_0000000140BB4BD0()->Free(g_0000000141ED23B0.pBuffer);
    g_0000000141ED23B0 = State_1400E35C0();
}
