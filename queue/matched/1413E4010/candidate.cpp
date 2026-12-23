class IProvider
{
public:
    virtual ~IProvider();
};
extern IProvider* SetLimitedTimeEventStatusRequest_default_instance_;   // 0x0000000141E10798
extern IProvider* g_0000000141E107A0;   // 0x0000000141E107A0

// 0x00000001413E4010
void sub_00000001413E4010()
{
    delete SetLimitedTimeEventStatusRequest_default_instance_;
    delete g_0000000141E107A0;
}
