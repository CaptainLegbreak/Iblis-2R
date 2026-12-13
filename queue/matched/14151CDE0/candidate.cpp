struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E11370;          // 0x0000000141E11370

// 0x000000014151CDE0
void sub_000000014151CDE0()
{
    delete g_0000000141E11370;
}
