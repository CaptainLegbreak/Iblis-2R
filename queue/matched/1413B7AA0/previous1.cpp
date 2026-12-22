struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413B7E30();   // 0x00000001413B7E30
extern IProvider* g_0000000141E105D0;   // 0x0000000141E105D0

// 0x00000001413B7AA0
void* sub_00000001413B7AA0(void* pThis, void* pOut)
{
    if (!g_0000000141E105D0)
        sub_00000001413B7E30();
    g_0000000141E105D0->Get(pOut);
    return pOut;
}
