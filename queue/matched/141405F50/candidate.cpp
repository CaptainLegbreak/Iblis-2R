struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E10930;   // 0x0000000141E10930

// 0x0000000141405F50
void* sub_0000000141405F50(void* pThis, void* pOut)
{
    if (!g_0000000141E10930)
        sub_0000000141406AB0();
    g_0000000141E10930->Get(pOut);
    return pOut;
}
