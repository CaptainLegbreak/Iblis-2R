struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E108E8;   // 0x0000000141E108E8

// 0x0000000141405FF0
void* sub_0000000141405FF0(void* pThis, void* pOut)
{
    if (!g_0000000141E108E8)
        sub_0000000141406AB0();
    g_0000000141E108E8->Get(pOut);
    return pOut;
}
