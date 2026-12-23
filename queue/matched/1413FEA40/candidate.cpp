class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* g_0000000141E10898;   // 0x0000000141E10898
extern IProvider* g_0000000141E108A0;   // 0x0000000141E108A0

// 0x00000001413FEA40
void sub_00000001413FEA40()
{
    delete g_0000000141E10898;
    delete g_0000000141E108A0;
}
