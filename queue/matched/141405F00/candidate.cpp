struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E10900;   // 0x0000000141E10900

// 0x0000000141405F00
void* sub_0000000141405F00(void* pThis, void* pOut)
{
    if (!g_0000000141E10900)
        sub_0000000141406AB0();
    g_0000000141E10900->Get(pOut);
    return pOut;
}
