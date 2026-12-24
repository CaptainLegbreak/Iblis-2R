// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141332D40
{
    virtual ~Deletable_0000000141332D40();
};

extern Deletable_0000000141332D40* g_0000000141D21440;   // 0x0000000141D21440
extern Deletable_0000000141332D40* g_0000000141D21450;   // 0x0000000141D21450
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_0000000141332D40* g_0000000141D21428;   // 0x0000000141D21428
extern Deletable_0000000141332D40* g_0000000141D21448;   // 0x0000000141D21448
extern Deletable_0000000141332D40* g_0000000141D21458;   // 0x0000000141D21458
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_0000000141332D40* g_0000000141D21430;   // 0x0000000141D21430
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_0000000141332D40* g_0000000141D21438;   // 0x0000000141D21438
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x0000000141332D40
void sub_0000000141332D40()
{
    delete g_0000000141D21440;
    delete g_0000000141D21450;
    delete g_0000000141D21428;
    delete g_0000000141D21448;
    delete g_0000000141D21458;
    delete g_0000000141D21430;
    delete g_0000000141D21438;
}
