class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141D21650;   // 0x0000000141D21650
extern IProvider* g_0000000141D21648;   // 0x0000000141D21648

// 0x0000000141364E60
void sub_0000000141364E60()
{
    delete g_0000000141D21650;
    delete g_0000000141D21648;
}
