struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413E5040();   // 0x00000001413E5040
extern IProvider* g_0000000141E10810;   // 0x0000000141E10810

// 0x00000001413EF750
void* sub_00000001413EF750(void* pThis, void* pOut)
{
    if (!g_0000000141E10810)
        sub_00000001413E5040();
    g_0000000141E10810->Get(pOut);
    return pOut;
}
