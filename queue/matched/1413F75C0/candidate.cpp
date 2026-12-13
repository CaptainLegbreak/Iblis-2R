struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F4FA0();   // 0x00000001413F4FA0
extern IProvider* g_0000000141E10878;   // 0x0000000141E10878

// 0x00000001413F75C0
void* sub_00000001413F75C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10878)
        sub_00000001413F4FA0();
    g_0000000141E10878->Get(pOut);
    return pOut;
}
