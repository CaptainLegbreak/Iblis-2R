struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern IProvider* g_0000000141E108B0;   // 0x0000000141E108B0

// 0x0000000141405E60
void* sub_0000000141405E60(void* pThis, void* pOut)
{
    if (!g_0000000141E108B0)
        sub_0000000141406AB0();
    g_0000000141E108B0->Get(pOut);
    return pOut;
}
