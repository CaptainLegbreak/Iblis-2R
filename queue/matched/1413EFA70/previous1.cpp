struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413E5040();   // 0x00000001413E5040
extern IProvider* g_0000000141E10828;   // 0x0000000141E10828

// 0x00000001413EFA70
void* sub_00000001413EFA70(void* pThis, void* pOut)
{
    if (!g_0000000141E10828)
        sub_00000001413E5040();
    g_0000000141E10828->Get(pOut);
    return pOut;
}
