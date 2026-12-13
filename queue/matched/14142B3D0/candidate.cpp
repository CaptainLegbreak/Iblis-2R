struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A98;          // 0x0000000141E10A98

// 0x000000014142B3D0
void sub_000000014142B3D0()
{
    delete g_0000000141E10A98;
}
