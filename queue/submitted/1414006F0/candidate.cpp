struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413FEA80();   // 0x00000001413FEA80
extern IProvider* g_0000000141E10898;   // 0x0000000141E10898

// 0x00000001414006F0
void* sub_00000001414006F0(void* pThis, void* pOut)
{
    if (!g_0000000141E10898)
        sub_00000001413FEA80();
    g_0000000141E10898->Get(pOut);
    return pOut;
}
