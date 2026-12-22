struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413BCB00();   // 0x00000001413BCB00
extern IProvider* g_0000000141E10608;   // 0x0000000141E10608

// 0x00000001413B43C0
void* sub_00000001413B43C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10608)
        sub_00000001413BCB00();
    g_0000000141E10608->Get(pOut);
    return pOut;
}
