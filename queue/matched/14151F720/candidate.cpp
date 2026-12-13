struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E11380;          // 0x0000000141E11380

// 0x000000014151F720
void sub_000000014151F720()
{
    delete g_0000000141E11380;
}
