struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E108C0;   // 0x0000000141E108C0

// 0x0000000141406230
void* sub_0000000141406230(void* pThis, void* pOut)
{
    if (!g_0000000141E108C0)
        sub_0000000141406AB0();
    g_0000000141E108C0->Get(pOut);
    return pOut;
}
