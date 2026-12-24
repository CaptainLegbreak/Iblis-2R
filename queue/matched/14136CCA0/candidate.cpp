struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014136B5A0();   // 0x000000014136B5A0
extern IProvider* g_0000000141D21678;   // 0x0000000141D21678

// 0x000000014136CCA0
void* sub_000000014136CCA0(void* pThis, void* pOut)
{
    if (!g_0000000141D21678)
        sub_000000014136B5A0();
    g_0000000141D21678->Get(pOut);
    return pOut;
}
