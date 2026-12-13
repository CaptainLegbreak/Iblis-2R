struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10880;          // 0x0000000141E10880

// 0x00000001413F8ED0
void sub_00000001413F8ED0()
{
    delete g_0000000141E10880;
}
