struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413E5040();   // 0x00000001413E5040
extern IProvider* g_0000000141E107D0;   // 0x0000000141E107D0

// 0x00000001413EF7A0
void* sub_00000001413EF7A0(void* pThis, void* pOut)
{
    if (!g_0000000141E107D0)
        sub_00000001413E5040();
    g_0000000141E107D0->Get(pOut);
    return pOut;
}
