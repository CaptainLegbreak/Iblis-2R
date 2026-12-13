// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141282EF0
{
    virtual ~Deletable_0000000141282EF0();
};

extern Deletable_0000000141282EF0* g_0000000141E10340;   // 0x0000000141E10340
extern Deletable_0000000141282EF0* g_0000000141F67A20;   // 0x0000000141F67A20
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141282EF0* g_0000000141E10338;   // 0x0000000141E10338
extern Deletable_0000000141282EF0* g_0000000141F67A18;   // 0x0000000141F67A18
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141282EF0
void sub_0000000141282EF0()
{
    delete g_0000000141E10340;
    delete g_0000000141F67A20;
    delete g_0000000141E10338;
    delete g_0000000141F67A18;
}
