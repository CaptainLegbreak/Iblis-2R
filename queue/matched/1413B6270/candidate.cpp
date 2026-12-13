struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_000000014141AE30();   // 0x000000014141AE30
extern IProvider* g_0000000141E109E0;   // 0x0000000141E109E0

// 0x00000001413B6270
void* sub_00000001413B6270(void* pThis, void* pOut)
{
    if (!g_0000000141E109E0)
        sub_000000014141AE30();
    g_0000000141E109E0->Get(pOut);
    return pOut;
}
