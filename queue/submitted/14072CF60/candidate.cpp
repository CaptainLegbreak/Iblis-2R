// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014072CF60
{
    virtual ~Deletable_000000014072CF60();
};

extern Deletable_000000014072CF60* g_0000000141DDCDA8;   // 0x0000000141DDCDA8
extern Deletable_000000014072CF60* g_0000000141EF8328;   // 0x0000000141EF8328
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014072CF60* g_0000000141DDCDB0;   // 0x0000000141DDCDB0
extern Deletable_000000014072CF60* g_0000000141EF8330;   // 0x0000000141EF8330
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014072CF60
void sub_000000014072CF60()
{
    delete g_0000000141DDCDA8;
    delete g_0000000141EF8328;
    delete g_0000000141DDCDB0;
    delete g_0000000141EF8330;
}
