// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412290C0
{
    virtual ~Deletable_00000001412290C0();
};

extern Deletable_00000001412290C0* g_0000000141E0FFD8;   // 0x0000000141E0FFD8
extern Deletable_00000001412290C0* g_0000000141F67290;   // 0x0000000141F67290
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412290C0* g_0000000141E0FFD0;   // 0x0000000141E0FFD0
extern Deletable_00000001412290C0* g_0000000141F67298;   // 0x0000000141F67298
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412290C0* g_0000000141E0FFC0;   // 0x0000000141E0FFC0
extern Deletable_00000001412290C0* g_0000000141F672A8;   // 0x0000000141F672A8
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412290C0* g_0000000141E0FFC8;   // 0x0000000141E0FFC8
extern Deletable_00000001412290C0* g_0000000141F67268;   // 0x0000000141F67268
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412290C0* g_0000000141E0FFB8;   // 0x0000000141E0FFB8
extern Deletable_00000001412290C0* g_0000000141F67260;   // 0x0000000141F67260
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412290C0
void sub_00000001412290C0()
{
    delete g_0000000141E0FFD8;
    delete g_0000000141F67290;
    delete g_0000000141E0FFD0;
    delete g_0000000141F67298;
    delete g_0000000141E0FFC0;
    delete g_0000000141F672A8;
    delete g_0000000141E0FFC8;
    delete g_0000000141F67268;
    delete g_0000000141E0FFB8;
    delete g_0000000141F67260;
}
