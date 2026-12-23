struct D2UnknownIface
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void sub_00000001413F8EF0();   // 0x00000001413F8EF0
extern D2UnknownIface* g_0000000141E10880;   // 0x0000000141E10880

// 0x00000001413FA2D0
void* sub_00000001413FA2D0(void* pThis, void* pOut)
{
    if (!g_0000000141E10880)
        sub_00000001413F8EF0();
    g_0000000141E10880->Get(pOut);
    return pOut;
}
