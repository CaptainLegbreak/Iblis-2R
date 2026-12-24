struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21670;          // 0x0000000141D21670

// 0x000000014136A0E0
void sub_000000014136A0E0()
{
    delete g_0000000141D21670;
}
