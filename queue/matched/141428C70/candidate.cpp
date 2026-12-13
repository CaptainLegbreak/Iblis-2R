struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A80;          // 0x0000000141E10A80

// 0x0000000141428C70
void sub_0000000141428C70()
{
    delete g_0000000141E10A80;
}
