// Protobuf's ShutdownFile: deletes each message's default instance and reflection.
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D216F8;   // 0x0000000141D216F8
extern IProvider* g_0000000141D216B8;   // 0x0000000141D216B8
extern IProvider* g_0000000141D21720;   // 0x0000000141D21720
extern IProvider* g_0000000141D21718;   // 0x0000000141D21718
extern IProvider* g_0000000141D216D8;   // 0x0000000141D216D8
extern IProvider* g_0000000141D216E8;   // 0x0000000141D216E8
extern IProvider* g_0000000141D216B0;   // 0x0000000141D216B0
extern IProvider* g_0000000141D21708;   // 0x0000000141D21708
extern IProvider* g_0000000141D216C8;   // 0x0000000141D216C8
extern IProvider* g_0000000141D21710;   // 0x0000000141D21710
extern IProvider* g_0000000141D216E0;   // 0x0000000141D216E0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern IProvider* g_0000000141D216C0;   // 0x0000000141D216C0
extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141D21698
extern IProvider* g_0000000141D216F0;   // 0x0000000141D216F0
extern IProvider* g_0000000141D216A0;   // 0x0000000141D216A0
extern IProvider* g_0000000141D216A8;   // 0x0000000141D216A8
extern IProvider* g_0000000141D21700;   // 0x0000000141D21700
extern IProvider* g_0000000141D216D0;   // 0x0000000141D216D0

// 0x0000000141377AF0
void sub_0000000141377AF0()
{
    delete g_0000000141D216F8;
    delete g_0000000141D216B8;
    delete g_0000000141D21720;
    delete g_0000000141D21718;
    delete g_0000000141D216D8;
    delete g_0000000141D216E8;
    delete g_0000000141D216B0;
    delete g_0000000141D21708;
    delete g_0000000141D216C8;
    delete g_0000000141D21710;
    delete g_0000000141D216E0;
    delete g_0000000141D216C0;
    delete NewInviteRequest_default_instance_;
    delete g_0000000141D216F0;
    delete g_0000000141D216A0;
    delete g_0000000141D216A8;
    delete g_0000000141D21700;
    delete g_0000000141D216D0;
}
