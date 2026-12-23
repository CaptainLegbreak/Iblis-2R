// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141E10738;   // 0x0000000141E10738
extern IProvider* g_0000000141E10760;   // 0x0000000141E10760
extern IProvider* g_0000000141E10748;   // 0x0000000141E10748
extern IProvider* g_0000000141E10780;   // 0x0000000141E10780
extern IProvider* g_0000000141E10768;   // 0x0000000141E10768
extern IProvider* g_0000000141E10710;   // 0x0000000141E10710
extern IProvider* g_0000000141E10740;   // 0x0000000141E10740
extern IProvider* g_0000000141E10728;   // 0x0000000141E10728
extern IProvider* g_0000000141E10778;   // 0x0000000141E10778
extern IProvider* g_0000000141E10788;   // 0x0000000141E10788
extern IProvider* g_0000000141E10758;   // 0x0000000141E10758
extern IProvider* g_0000000141E10718;   // 0x0000000141E10718
extern IProvider* g_0000000141E10770;   // 0x0000000141E10770
extern IProvider* g_0000000141E10750;   // 0x0000000141E10750
extern IProvider* g_0000000141E10720;   // 0x0000000141E10720
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141E10708
extern IProvider* g_0000000141E10790;   // 0x0000000141E10790
extern IProvider* g_0000000141E10730;   // 0x0000000141E10730

// 0x00000001413D1F30
void sub_00000001413D1F30()
{
    delete g_0000000141E10738;
    delete g_0000000141E10760;
    delete g_0000000141E10748;
    delete g_0000000141E10780;
    delete g_0000000141E10768;
    delete g_0000000141E10710;
    delete g_0000000141E10740;
    delete g_0000000141E10728;
    delete g_0000000141E10778;
    delete g_0000000141E10788;
    delete g_0000000141E10758;
    delete g_0000000141E10718;
    delete g_0000000141E10770;
    delete g_0000000141E10750;
    delete g_0000000141E10720;
    delete GameMatchmakeResponse_default_instance_;
    delete g_0000000141E10790;
    delete g_0000000141E10730;
}
