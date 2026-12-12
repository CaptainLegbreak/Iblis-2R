struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F1CA0();   // 0x00000001413F1CA0
extern IProvider* g_0000000141E10848;   // 0x0000000141E10848

// 0x00000001413F3AE0
void* sub_00000001413F3AE0(void* pThis, void* pOut)
{
    if (!g_0000000141E10848)
        sub_00000001413F1CA0();
    g_0000000141E10848->Get(pOut);
    return pOut;
}
