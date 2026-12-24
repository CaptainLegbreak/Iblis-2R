class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141D21690;   // 0x0000000141D21690
extern IProvider* g_0000000141D21688;   // 0x0000000141D21688

// 0x000000014136FC40
void sub_000000014136FC40()
{
    delete g_0000000141D21690;
    delete g_0000000141D21688;
}
