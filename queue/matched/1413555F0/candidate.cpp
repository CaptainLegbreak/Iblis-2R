class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* SetLimitedTimeEventStatusRequest_default_instance_;   // 0x0000000141D21588
extern IProvider* g_0000000141D21590;   // 0x0000000141D21590

// 0x00000001413555F0
void sub_00000001413555F0()
{
    delete SetLimitedTimeEventStatusRequest_default_instance_;
    delete g_0000000141D21590;
}
