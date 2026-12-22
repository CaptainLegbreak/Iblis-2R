struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001414127B0();   // 0x00000001414127B0
extern IProvider* g_0000000141E10990;   // 0x0000000141E10990

// 0x00000001414192C0
void* sub_00000001414192C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10990)
        sub_00000001414127B0();
    g_0000000141E10990->Get(pOut);
    return pOut;
}
