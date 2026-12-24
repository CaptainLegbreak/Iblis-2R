struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22160;          // 0x0000000141D22160

// 0x000000014148E7A0
void sub_000000014148E7A0()
{
    delete g_0000000141D22160;
}
