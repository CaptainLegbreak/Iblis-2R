struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_0000000141424650();   // 0x0000000141424650
extern IProvider* g_0000000141E10A50;   // 0x0000000141E10A50

// 0x0000000141426350
void* sub_0000000141426350(void* pThis, void* pOut)
{
    if (!g_0000000141E10A50)
        sub_0000000141424650();
    g_0000000141E10A50->Get(pOut);
    return pOut;
}
