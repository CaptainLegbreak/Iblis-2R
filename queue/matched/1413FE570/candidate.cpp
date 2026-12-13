struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413C5290();   // 0x00000001413C5290
extern IProvider* g_0000000141E10688;   // 0x0000000141E10688

// 0x00000001413FE570
void* sub_00000001413FE570(void* pThis, void* pOut)
{
    if (!g_0000000141E10688)
        sub_00000001413C5290();
    g_0000000141E10688->Get(pOut);
    return pOut;
}
