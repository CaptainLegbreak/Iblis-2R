struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141D218A0;          // 0x0000000141D218A0

// 0x000000014139F7B0
void sub_000000014139F7B0()
{
    delete g_0000000141D218A0;
}
