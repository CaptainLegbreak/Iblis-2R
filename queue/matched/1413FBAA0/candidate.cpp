struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413FA3A0();   // 0x00000001413FA3A0
extern IProvider* g_0000000141E10890;   // 0x0000000141E10890

// 0x00000001413FBAA0
void* sub_00000001413FBAA0(void* pThis, void* pOut)
{
    if (!g_0000000141E10890)
        sub_00000001413FA3A0();
    g_0000000141E10890->Get(pOut);
    return pOut;
}
