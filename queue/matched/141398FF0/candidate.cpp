struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21868;          // 0x0000000141D21868

// 0x0000000141398FF0
void sub_0000000141398FF0()
{
    delete g_0000000141D21868;
}
