// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412C2E70
{
    virtual ~Deletable_00000001412C2E70();
};

extern Deletable_00000001412C2E70* g_0000000141E10590;   // 0x0000000141E10590
extern Deletable_00000001412C2E70* g_0000000141F67F10;   // 0x0000000141F67F10
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412C2E70* g_0000000141E10580;   // 0x0000000141E10580
extern Deletable_00000001412C2E70* g_0000000141F67F28;   // 0x0000000141F67F28
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412C2E70* g_0000000141E10588;   // 0x0000000141E10588
extern Deletable_00000001412C2E70* g_0000000141F67F00;   // 0x0000000141F67F00
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412C2E70
void sub_00000001412C2E70()
{
    delete g_0000000141E10590;
    delete g_0000000141F67F10;
    delete g_0000000141E10580;
    delete g_0000000141F67F28;
    delete g_0000000141E10588;
    delete g_0000000141F67F00;
}
