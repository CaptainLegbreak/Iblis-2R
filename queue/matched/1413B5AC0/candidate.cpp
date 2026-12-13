struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413C1180();   // 0x00000001413C1180
extern IProvider* g_0000000141E10660;   // 0x0000000141E10660

// 0x00000001413B5AC0
void* sub_00000001413B5AC0(void* pThis, void* pOut)
{
    if (!g_0000000141E10660)
        sub_00000001413C1180();
    g_0000000141E10660->Get(pOut);
    return pOut;
}
