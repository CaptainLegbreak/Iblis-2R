// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140725C30
{
    virtual ~Deletable_0000000140725C30();
};

extern Deletable_0000000140725C30* ActUpdated_default_instance_;   // 0x0000000141DDCD80
extern Deletable_0000000140725C30* g_0000000141EF82B0;   // 0x0000000141EF82B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000140725C30* g_0000000141DDCD78;   // 0x0000000141DDCD78
extern Deletable_0000000140725C30* g_0000000141EF82B8;   // 0x0000000141EF82B8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000140725C30
void sub_0000000140725C30()
{
    delete ActUpdated_default_instance_;
    delete g_0000000141EF82B0;
    delete g_0000000141DDCD78;
    delete g_0000000141EF82B8;
}
