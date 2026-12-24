// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D21530;   // 0x0000000141D21530
extern IProvider* g_0000000141D21528;   // 0x0000000141D21528
extern IProvider* g_0000000141D21540;   // 0x0000000141D21540
extern IProvider* g_0000000141D21568;   // 0x0000000141D21568
extern IProvider* g_0000000141D21560;   // 0x0000000141D21560
extern IProvider* g_0000000141D21550;   // 0x0000000141D21550
extern IProvider* g_0000000141D21538;   // 0x0000000141D21538
extern IProvider* g_0000000141D21508;   // 0x0000000141D21508
extern IProvider* g_0000000141D21570;   // 0x0000000141D21570
extern IProvider* g_0000000141D21578;   // 0x0000000141D21578
extern IProvider* g_0000000141D21520;   // 0x0000000141D21520
extern IProvider* g_0000000141D21500;   // 0x0000000141D21500
extern IProvider* g_0000000141D21558;   // 0x0000000141D21558
extern IProvider* g_0000000141D21518;   // 0x0000000141D21518
extern IProvider* g_0000000141D214F8;   // 0x0000000141D214F8
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141D21580
extern IProvider* g_0000000141D21548;   // 0x0000000141D21548
extern IProvider* g_0000000141D21510;   // 0x0000000141D21510

// 0x0000000141343760
void sub_0000000141343760()
{
    delete g_0000000141D21530;
    delete g_0000000141D21528;
    delete g_0000000141D21540;
    delete g_0000000141D21568;
    delete g_0000000141D21560;
    delete g_0000000141D21550;
    delete g_0000000141D21538;
    delete g_0000000141D21508;
    delete g_0000000141D21570;
    delete g_0000000141D21578;
    delete g_0000000141D21520;
    delete g_0000000141D21500;
    delete g_0000000141D21558;
    delete g_0000000141D21518;
    delete g_0000000141D214F8;
    delete GameMatchmakeResponse_default_instance_;
    delete g_0000000141D21548;
    delete g_0000000141D21510;
}
