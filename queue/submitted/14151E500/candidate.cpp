struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E11378;          // 0x0000000141E11378

// 0x000000014151E500
void sub_000000014151E500()
{
    delete g_0000000141E11378;
}
