struct D2UnknownIface
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014136A100();   // 0x000000014136A100
extern D2UnknownIface* g_0000000141D21670;   // 0x0000000141D21670

// 0x000000014136B4E0
void* sub_000000014136B4E0(void* pThis, void* pOut)
{
    if (!g_0000000141D21670)
        sub_000000014136A100();
    g_0000000141D21670->Get(pOut);
    return pOut;
}
