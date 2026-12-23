// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141266DA0
{
    virtual ~Deletable_0000000141266DA0();
};

extern Deletable_0000000141266DA0* g_0000000141E10228;   // 0x0000000141E10228
extern Deletable_0000000141266DA0* g_0000000141F677B0;   // 0x0000000141F677B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_0000000141266DA0* g_0000000141E10220;   // 0x0000000141E10220
extern Deletable_0000000141266DA0* g_0000000141F677C0;   // 0x0000000141F677C0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x0000000141266DA0
void sub_0000000141266DA0()
{
    delete g_0000000141E10228;
    delete g_0000000141F677B0;
    delete g_0000000141E10220;
    delete g_0000000141F677C0;
}
