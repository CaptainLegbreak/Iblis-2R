struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D21850;          // 0x0000000141D21850

// 0x0000000141397640
void sub_0000000141397640()
{
    delete g_0000000141D21850;
}
