struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413D20D0();   // 0x00000001413D20D0
extern IProvider* g_0000000141E10780;   // 0x0000000141E10780

// 0x00000001413E32F0
void* sub_00000001413E32F0(void* pThis, void* pOut)
{
    if (!g_0000000141E10780)
        sub_00000001413D20D0();
    g_0000000141E10780->Get(pOut);
    return pOut;
}
