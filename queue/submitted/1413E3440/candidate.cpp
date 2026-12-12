struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413D20D0();   // 0x00000001413D20D0
extern IProvider* g_0000000141E10778;   // 0x0000000141E10778

// 0x00000001413E3440
void* sub_00000001413E3440(void* pThis, void* pOut)
{
    if (!g_0000000141E10778)
        sub_00000001413D20D0();
    g_0000000141E10778->Get(pOut);
    return pOut;
}
