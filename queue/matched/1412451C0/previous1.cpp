// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412451C0
{
    virtual ~Deletable_00000001412451C0();
};

extern Deletable_00000001412451C0* g_0000000141E100E0;   // 0x0000000141E100E0
extern Deletable_00000001412451C0* g_0000000141F674F8;   // 0x0000000141F674F8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100F8;   // 0x0000000141E100F8
extern Deletable_00000001412451C0* g_0000000141F674E8;   // 0x0000000141F674E8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100D0;   // 0x0000000141E100D0
extern Deletable_00000001412451C0* g_0000000141F67508;   // 0x0000000141F67508
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100E8;   // 0x0000000141E100E8
extern Deletable_00000001412451C0* g_0000000141F674E0;   // 0x0000000141F674E0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100F0;   // 0x0000000141E100F0
extern Deletable_00000001412451C0* g_0000000141F67500;   // 0x0000000141F67500
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100C8;   // 0x0000000141E100C8
extern Deletable_00000001412451C0* g_0000000141F674A8;   // 0x0000000141F674A8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412451C0* g_0000000141E100D8;   // 0x0000000141E100D8
extern Deletable_00000001412451C0* g_0000000141F674B0;   // 0x0000000141F674B0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412451C0
void sub_00000001412451C0()
{
    delete g_0000000141E100E0;
    delete g_0000000141F674F8;
    delete g_0000000141E100F8;
    delete g_0000000141F674E8;
    delete g_0000000141E100D0;
    delete g_0000000141F67508;
    delete g_0000000141E100E8;
    delete g_0000000141F674E0;
    delete g_0000000141E100F0;
    delete g_0000000141F67500;
    delete g_0000000141E100C8;
    delete g_0000000141F674A8;
    delete g_0000000141E100D8;
    delete g_0000000141F674B0;
}
