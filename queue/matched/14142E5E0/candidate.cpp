struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10AB0;          // 0x0000000141E10AB0

// 0x000000014142E5E0
void sub_000000014142E5E0()
{
    delete g_0000000141E10AB0;
}
