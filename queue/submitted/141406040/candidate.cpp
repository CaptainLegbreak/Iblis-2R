struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E10918;   // 0x0000000141E10918

// 0x0000000141406040
void* sub_0000000141406040(void* pThis, void* pOut)
{
    if (!g_0000000141E10918)
        sub_0000000141406AB0();
    g_0000000141E10918->Get(pOut);
    return pOut;
}
