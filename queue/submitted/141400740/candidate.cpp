struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413FEA80();   // 0x00000001413FEA80
extern IProvider* g_0000000141E108A0;   // 0x0000000141E108A0

// 0x0000000141400740
void* sub_0000000141400740(void* pThis, void* pOut)
{
    if (!g_0000000141E108A0)
        sub_00000001413FEA80();
    g_0000000141E108A0->Get(pOut);
    return pOut;
}
