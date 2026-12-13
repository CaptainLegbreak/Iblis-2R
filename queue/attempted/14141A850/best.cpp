struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E109D0;          // 0x0000000141E109D0

// 0x000000014141A850
void sub_000000014141A850()
{
    delete g_0000000141E109D0;
}
