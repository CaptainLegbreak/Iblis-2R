struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10840;          // 0x0000000141E10840

// 0x00000001413F0250
void sub_00000001413F0250()
{
    delete g_0000000141E10840;
}
