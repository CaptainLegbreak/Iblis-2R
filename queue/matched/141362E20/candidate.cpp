class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141D21640;   // 0x0000000141D21640
extern IProvider* g_0000000141D21638;   // 0x0000000141D21638

// 0x0000000141362E20
void sub_0000000141362E20()
{
    delete g_0000000141D21640;
    delete g_0000000141D21638;
}
