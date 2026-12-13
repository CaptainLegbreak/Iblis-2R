struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A88;          // 0x0000000141E10A88

// 0x0000000141429880
void sub_0000000141429880()
{
    delete g_0000000141E10A88;
}
