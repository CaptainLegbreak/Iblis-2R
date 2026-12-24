// Resets the global state g_0000000141DE30E0: runs 0x1400CBE80 on it, takes its size at +0x10 off the running total
// g_0000000141DE30B4, frees its buffer at +0x08, then clears the whole 0x1018-byte state.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct State_1400CBFB0
{
    void* p00;                                  // 0x00
    void* pBuffer;                              // 0x08
    unsigned int nSize;                         // 0x10
    char aData[0x1018 - 0x14];
};

extern State_1400CBFB0 g_0000000141DE30E0;   // 0x0000000141DE30E0
extern unsigned int g_0000000141DE30B4;   // 0x0000000141DE30B4
void sub_00000001400CBE80(State_1400CBFB0* pState);   // 0x00000001400CBE80

// 0x00000001400CBFB0
void sub_00000001400CBFB0()
{
    sub_00000001400CBE80(&g_0000000141DE30E0);
    g_0000000141DE30B4 -= g_0000000141DE30E0.nSize;
    if (g_0000000141DE30E0.pBuffer)
        sub_0000000140B3AC60()->Free(g_0000000141DE30E0.pBuffer);
    g_0000000141DE30E0 = State_1400CBFB0();
}
