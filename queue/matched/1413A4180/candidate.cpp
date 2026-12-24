struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D218D0;          // 0x0000000141D218D0

// 0x00000001413A4180
void sub_00000001413A4180()
{
    delete g_0000000141D218D0;
}
