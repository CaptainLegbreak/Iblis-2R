struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D220E0;          // 0x0000000141D220E0

// 0x0000000141481F60
void sub_0000000141481F60()
{
    delete g_0000000141D220E0;
}
