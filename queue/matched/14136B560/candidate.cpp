class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141D21678;   // 0x0000000141D21678
extern IProvider* g_0000000141D21680;   // 0x0000000141D21680

// 0x000000014136B560
void sub_000000014136B560()
{
    delete g_0000000141D21678;
    delete g_0000000141D21680;
}
