struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21630;          // 0x0000000141D21630

// 0x0000000141361410
void sub_0000000141361410()
{
    delete g_0000000141D21630;
}
