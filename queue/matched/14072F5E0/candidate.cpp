// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014072F5E0
{
    virtual ~Deletable_000000014072F5E0();
};

extern Deletable_000000014072F5E0* PlayerDied_default_instance_;   // 0x0000000141DDCDB8
extern Deletable_000000014072F5E0* g_0000000141EF8350;   // 0x0000000141EF8350
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014072F5E0* g_0000000141DDCDC0;   // 0x0000000141DDCDC0
extern Deletable_000000014072F5E0* g_0000000141EF8340;   // 0x0000000141EF8340
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014072F5E0
void sub_000000014072F5E0()
{
    delete PlayerDied_default_instance_;
    delete g_0000000141EF8350;
    delete g_0000000141DDCDC0;
    delete g_0000000141EF8340;
}
