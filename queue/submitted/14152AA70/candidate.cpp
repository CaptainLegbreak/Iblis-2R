struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E113C8;          // 0x0000000141E113C8

// 0x000000014152AA70
void sub_000000014152AA70()
{
    delete g_0000000141E113C8;
}
