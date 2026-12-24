struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22170;          // 0x0000000141D22170

// 0x00000001414910E0
void sub_00000001414910E0()
{
    delete g_0000000141D22170;
}
