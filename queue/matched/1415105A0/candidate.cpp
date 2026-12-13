struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E112F0;          // 0x0000000141E112F0

// 0x00000001415105A0
void sub_00000001415105A0()
{
    delete g_0000000141E112F0;
}
