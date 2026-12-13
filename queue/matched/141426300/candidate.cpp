struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141426490();   // 0x0000000141426490
extern IProvider* g_0000000141E10A60;   // 0x0000000141E10A60

// 0x0000000141426300
void* sub_0000000141426300(void* pThis, void* pOut)
{
    if (!g_0000000141E10A60)
        sub_0000000141426490();
    g_0000000141E10A60->Get(pOut);
    return pOut;
}
