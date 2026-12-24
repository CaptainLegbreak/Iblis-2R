struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21870;          // 0x0000000141D21870

// 0x0000000141399E40
void sub_0000000141399E40()
{
    delete g_0000000141D21870;
}
