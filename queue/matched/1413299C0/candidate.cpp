// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413299C0
{
    virtual ~Deletable_00000001413299C0();
};

extern Deletable_00000001413299C0* g_0000000141D213B8;   // 0x0000000141D213B8
extern Deletable_00000001413299C0* g_0000000141D213A8;   // 0x0000000141D213A8
extern Deletable_00000001413299C0* g_0000000141D213B0;   // 0x0000000141D213B0
extern Deletable_00000001413299C0* g_0000000141D213D8;   // 0x0000000141D213D8
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413299C0* g_0000000141D213C8;   // 0x0000000141D213C8
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413299C0* g_0000000141D213C0;   // 0x0000000141D213C0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413299C0* g_0000000141D213A0;   // 0x0000000141D213A0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413299C0* g_0000000141D213E0;   // 0x0000000141D213E0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413299C0* g_0000000141D213D0;   // 0x0000000141D213D0
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x00000001413299C0
void sub_00000001413299C0()
{
    delete g_0000000141D213B8;
    delete g_0000000141D213A8;
    delete g_0000000141D213B0;
    delete g_0000000141D213D8;
    delete g_0000000141D213C8;
    delete g_0000000141D213C0;
    delete g_0000000141D213A0;
    delete g_0000000141D213E0;
    delete g_0000000141D213D0;
}
