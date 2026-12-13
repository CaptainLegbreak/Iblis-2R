struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10AD8;          // 0x0000000141E10AD8

// 0x0000000141431F50
void sub_0000000141431F50()
{
    delete g_0000000141E10AD8;
}
