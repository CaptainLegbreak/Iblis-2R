// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141236740
{
    virtual ~Deletable_0000000141236740();
};

extern Deletable_0000000141236740* g_0000000141E10028;   // 0x0000000141E10028
extern Deletable_0000000141236740* g_0000000141F67350;   // 0x0000000141F67350
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141236740* ChannelRole_default_instance_;   // 0x0000000141E10018
extern Deletable_0000000141236740* g_0000000141F67348;   // 0x0000000141F67348
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141236740* g_0000000141E10020;   // 0x0000000141E10020
extern Deletable_0000000141236740* g_0000000141F67360;   // 0x0000000141F67360
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141236740
void sub_0000000141236740()
{
    delete g_0000000141E10028;
    delete g_0000000141F67350;
    delete ChannelRole_default_instance_;
    delete g_0000000141F67348;
    delete g_0000000141E10020;
    delete g_0000000141F67360;
}
