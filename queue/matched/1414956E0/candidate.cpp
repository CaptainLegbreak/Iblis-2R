struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22190;          // 0x0000000141D22190

// 0x00000001414956E0
void sub_00000001414956E0()
{
    delete g_0000000141D22190;
}
