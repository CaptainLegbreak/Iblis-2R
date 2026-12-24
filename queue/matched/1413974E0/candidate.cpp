struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141397660();   // 0x0000000141397660
extern IProvider* g_0000000141D21850;   // 0x0000000141D21850

// 0x00000001413974E0
void* sub_00000001413974E0(void* pThis, void* pOut)
{
    if (!g_0000000141D21850)
        sub_0000000141397660();
    g_0000000141D21850->Get(pOut);
    return pOut;
}
