// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412507B0
{
    virtual ~Deletable_00000001412507B0();
};

extern Deletable_00000001412507B0* g_0000000141E10138;   // 0x0000000141E10138
extern Deletable_00000001412507B0* g_0000000141F675B0;   // 0x0000000141F675B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412507B0* g_0000000141E10128;   // 0x0000000141E10128
extern Deletable_00000001412507B0* g_0000000141F675A0;   // 0x0000000141F675A0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412507B0* g_0000000141E10130;   // 0x0000000141E10130
extern Deletable_00000001412507B0* g_0000000141F67588;   // 0x0000000141F67588
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412507B0
void sub_00000001412507B0()
{
    delete g_0000000141E10138;
    delete g_0000000141F675B0;
    delete g_0000000141E10128;
    delete g_0000000141F675A0;
    delete g_0000000141E10130;
    delete g_0000000141F67588;
}
