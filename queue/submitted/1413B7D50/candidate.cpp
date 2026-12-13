// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413B7D50
{
    virtual ~Deletable_00000001413B7D50();
};

extern Deletable_00000001413B7D50* g_0000000141E105E8;   // 0x0000000141E105E8
extern Deletable_00000001413B7D50* g_0000000141E105E0;   // 0x0000000141E105E0
extern Deletable_00000001413B7D50* g_0000000141E105D8;   // 0x0000000141E105D8
extern Deletable_00000001413B7D50* g_0000000141E105C8;   // 0x0000000141E105C8
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413B7D50* g_0000000141E105C0;   // 0x0000000141E105C0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413B7D50* g_0000000141E105F0;   // 0x0000000141E105F0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413B7D50* g_0000000141E105B0;   // 0x0000000141E105B0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413B7D50* g_0000000141E105D0;   // 0x0000000141E105D0
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_00000001413B7D50* g_0000000141E105B8;   // 0x0000000141E105B8
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x00000001413B7D50
void sub_00000001413B7D50()
{
    delete g_0000000141E105E8;
    delete g_0000000141E105E0;
    delete g_0000000141E105D8;
    delete g_0000000141E105C8;
    delete g_0000000141E105C0;
    delete g_0000000141E105F0;
    delete g_0000000141E105B0;
    delete g_0000000141E105D0;
    delete g_0000000141E105B8;
}
