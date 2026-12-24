struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D21880;          // 0x0000000141D21880

// 0x000000014139B690
void sub_000000014139B690()
{
    delete g_0000000141D21880;
}
