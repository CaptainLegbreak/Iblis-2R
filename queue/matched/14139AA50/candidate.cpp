struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21878;          // 0x0000000141D21878

// 0x000000014139AA50
void sub_000000014139AA50()
{
    delete g_0000000141D21878;
}
