struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D218C8;          // 0x0000000141D218C8

// 0x00000001413A3120
void sub_00000001413A3120()
{
    delete g_0000000141D218C8;
}
