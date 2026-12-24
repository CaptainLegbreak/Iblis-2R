struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014138BA50();   // 0x000000014138BA50
extern IProvider* g_0000000141D217C0;   // 0x0000000141D217C0

// 0x0000000141326610
void* sub_0000000141326610(void* pThis, void* pOut)
{
    if (!g_0000000141D217C0)
        sub_000000014138BA50();
    g_0000000141D217C0->Get(pOut);
    return pOut;
}
