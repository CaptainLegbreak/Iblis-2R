struct D2UnknownIface
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F0270();   // 0x00000001413F0270
extern D2UnknownIface* g_0000000141E10840;   // 0x0000000141E10840

// 0x00000001413F1B30
void* sub_00000001413F1B30(void* pThis, void* pOut)
{
    if (!g_0000000141E10840)
        sub_00000001413F0270();
    g_0000000141E10840->Get(pOut);
    return pOut;
}
