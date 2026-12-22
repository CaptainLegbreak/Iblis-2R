struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413BE720();   // 0x00000001413BE720
extern IProvider* g_0000000141E10620;   // 0x0000000141E10620

// 0x00000001413B4370
void* sub_00000001413B4370(void* pThis, void* pOut)
{
    if (!g_0000000141E10620)
        sub_00000001413BE720();
    g_0000000141E10620->Get(pOut);
    return pOut;
}
