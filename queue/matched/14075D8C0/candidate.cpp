// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014075D8C0
{
    virtual ~Deletable_000000014075D8C0();
};

extern Deletable_000000014075D8C0* g_0000000141DDCEE0;   // 0x0000000141DDCEE0
extern Deletable_000000014075D8C0* g_0000000141EF8688;   // 0x0000000141EF8688
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014075D8C0* AttackerState_default_instance_;   // 0x0000000141DDCED8
extern Deletable_000000014075D8C0* g_0000000141EF8670;   // 0x0000000141EF8670
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014075D8C0
void sub_000000014075D8C0()
{
    delete g_0000000141DDCEE0;
    delete g_0000000141EF8688;
    delete AttackerState_default_instance_;
    delete g_0000000141EF8670;
}
