struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014141A870();   // 0x000000014141A870
extern IProvider* g_0000000141E109D0;   // 0x0000000141E109D0

// 0x00000001413B4990
void* sub_00000001413B4990(void* pThis, void* pOut)
{
    if (!g_0000000141E109D0)
        sub_000000014141A870();
    g_0000000141E109D0->Get(pOut);
    return pOut;
}
