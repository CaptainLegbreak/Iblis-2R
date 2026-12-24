struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D22140;          // 0x0000000141D22140

// 0x000000014148BD50
void sub_000000014148BD50()
{
    delete g_0000000141D22140;
}
