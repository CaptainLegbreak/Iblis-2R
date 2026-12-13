// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412A4480
{
    virtual ~Deletable_00000001412A4480();
};

extern Deletable_00000001412A4480* g_0000000141E10488;   // 0x0000000141E10488
extern Deletable_00000001412A4480* g_0000000141F67CC0;   // 0x0000000141F67CC0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412A4480* g_0000000141E10480;   // 0x0000000141E10480
extern Deletable_00000001412A4480* g_0000000141F67CE0;   // 0x0000000141F67CE0
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412A4480
void sub_00000001412A4480()
{
    delete g_0000000141E10488;
    delete g_0000000141F67CC0;
    delete g_0000000141E10480;
    delete g_0000000141F67CE0;
}
