struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413C1180();   // 0x00000001413C1180
extern IProvider* g_0000000141E10658;   // 0x0000000141E10658

// 0x00000001413B5A70
void* sub_00000001413B5A70(void* pThis, void* pOut)
{
    if (!g_0000000141E10658)
        sub_00000001413C1180();
    g_0000000141E10658->Get(pOut);
    return pOut;
}
