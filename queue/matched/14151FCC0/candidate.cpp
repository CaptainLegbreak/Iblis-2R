struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E11388;          // 0x0000000141E11388

// 0x000000014151FCC0
void sub_000000014151FCC0()
{
    delete g_0000000141E11388;
}
