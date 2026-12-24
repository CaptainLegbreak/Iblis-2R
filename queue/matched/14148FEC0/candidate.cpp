struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22168;          // 0x0000000141D22168

// 0x000000014148FEC0
void sub_000000014148FEC0()
{
    delete g_0000000141D22168;
}
