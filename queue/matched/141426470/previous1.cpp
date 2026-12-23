struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A60;          // 0x0000000141E10A60

// 0x0000000141426470
void sub_0000000141426470()
{
    delete g_0000000141E10A60;
}
