struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D221B8;          // 0x0000000141D221B8

// 0x000000014149C430
void sub_000000014149C430()
{
    delete g_0000000141D221B8;
}
