struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141420410();   // 0x0000000141420410
extern IProvider* g_0000000141E10A10;   // 0x0000000141E10A10

// 0x00000001413F8D30
void* sub_00000001413F8D30(void* pThis, void* pOut)
{
    if (!g_0000000141E10A10)
        sub_0000000141420410();
    g_0000000141E10A10->Get(pOut);
    return pOut;
}
