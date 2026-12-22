struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413D20D0();   // 0x00000001413D20D0
extern IProvider* g_0000000141E10770;   // 0x0000000141E10770

// 0x00000001413E3540
void* sub_00000001413E3540(void* pThis, void* pOut)
{
    if (!g_0000000141E10770)
        sub_00000001413D20D0();
    g_0000000141E10770->Get(pOut);
    return pOut;
}
