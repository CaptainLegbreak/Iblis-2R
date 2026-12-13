struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413E5040();   // 0x00000001413E5040
extern IProvider* g_0000000141E107C8;   // 0x0000000141E107C8

// 0x00000001413EF660
void* sub_00000001413EF660(void* pThis, void* pOut)
{
    if (!g_0000000141E107C8)
        sub_00000001413E5040();
    g_0000000141E107C8->Get(pOut);
    return pOut;
}
