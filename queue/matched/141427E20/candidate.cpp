struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10A78;          // 0x0000000141E10A78

// 0x0000000141427E20
void sub_0000000141427E20()
{
    delete g_0000000141E10A78;
}
