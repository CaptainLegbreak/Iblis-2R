struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10AB8;          // 0x0000000141E10AB8

// 0x000000014142F100
void sub_000000014142F100()
{
    delete g_0000000141E10AB8;
}
