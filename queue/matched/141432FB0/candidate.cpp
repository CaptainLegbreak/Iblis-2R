struct D2UnknownIface
{
    virtual ~D2UnknownIface();
};

extern D2UnknownIface* g_0000000141E10AE0;          // 0x0000000141E10AE0

// 0x0000000141432FB0
void sub_0000000141432FB0()
{
    delete g_0000000141E10AE0;
}
