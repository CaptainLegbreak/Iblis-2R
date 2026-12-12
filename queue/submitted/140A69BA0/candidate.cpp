struct IUnknownIface
{
    virtual void V00(int nArg);
};

extern IUnknownIface* g_0000000141F25B88;   // 0x0000000141F25B88

// 0x0000000140A69BA0
void sub_0000000140A69BA0()
{
    if (g_0000000141F25B88)
        g_0000000141F25B88->V00(1);
}
