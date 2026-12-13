struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413E4050();   // 0x00000001413E4050
extern IProvider* g_0000000141E107A0;   // 0x0000000141E107A0

// 0x00000001413B3A50
void* sub_00000001413B3A50(void* pThis, void* pOut)
{
    if (!g_0000000141E107A0)
        sub_00000001413E4050();
    g_0000000141E107A0->Get(pOut);
    return pOut;
}
