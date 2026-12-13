struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A90;          // 0x0000000141E10A90

// 0x000000014142A4C0
void sub_000000014142A4C0()
{
    delete g_0000000141E10A90;
}
