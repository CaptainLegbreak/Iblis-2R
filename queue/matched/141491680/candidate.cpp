struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22178;          // 0x0000000141D22178

// 0x0000000141491680
void sub_0000000141491680()
{
    delete g_0000000141D22178;
}
