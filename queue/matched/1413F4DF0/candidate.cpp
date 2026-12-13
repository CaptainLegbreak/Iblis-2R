struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F3CE0();   // 0x00000001413F3CE0
extern IProvider* g_0000000141E10858;   // 0x0000000141E10858

// 0x00000001413F4DF0
void* sub_00000001413F4DF0(void* pThis, void* pOut)
{
    if (!g_0000000141E10858)
        sub_00000001413F3CE0();
    g_0000000141E10858->Get(pOut);
    return pOut;
}
