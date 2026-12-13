struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E11350;          // 0x0000000141E11350

// 0x000000014151A390
void sub_000000014151A390()
{
    delete g_0000000141E11350;
}
