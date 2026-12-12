struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E113A0;          // 0x0000000141E113A0

// 0x0000000141523D20
void sub_0000000141523D20()
{
    delete g_0000000141E113A0;
}
