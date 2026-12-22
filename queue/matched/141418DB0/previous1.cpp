struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141416750();   // 0x0000000141416750
extern IProvider* g_0000000141E109A8;   // 0x0000000141E109A8

// 0x0000000141418DB0
void* sub_0000000141418DB0(void* pThis, void* pOut)
{
    if (!g_0000000141E109A8)
        sub_0000000141416750();
    g_0000000141E109A8->Get(pOut);
    return pOut;
}
