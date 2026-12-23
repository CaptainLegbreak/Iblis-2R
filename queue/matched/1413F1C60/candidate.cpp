class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141E10848;   // 0x0000000141E10848
extern IProvider* g_0000000141E10850;   // 0x0000000141E10850

// 0x00000001413F1C60
void sub_00000001413F1C60()
{
    delete g_0000000141E10848;
    delete g_0000000141E10850;
}
