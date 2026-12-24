struct D2UnknownIface
{
    virtual void V00(int nArg);
};

extern D2UnknownIface* g_0000000141D21888;   // 0x0000000141D21888

// 0x000000014139CAF0
void sub_000000014139CAF0()
{
    if (g_0000000141D21888)
        g_0000000141D21888->V00(1);
}
