struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F3CE0();   // 0x00000001413F3CE0
extern IProvider* g_0000000141E10860;   // 0x0000000141E10860

// 0x00000001413F4E40
void* sub_00000001413F4E40(void* pThis, void* pOut)
{
    if (!g_0000000141E10860)
        sub_00000001413F3CE0();
    g_0000000141E10860->Get(pOut);
    return pOut;
}
