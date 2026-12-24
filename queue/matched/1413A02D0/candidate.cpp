struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D218A8;          // 0x0000000141D218A8

// 0x00000001413A02D0
void sub_00000001413A02D0()
{
    delete g_0000000141D218A8;
}
