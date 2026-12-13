// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B7F80
{
    virtual ~Deletable_00000001412B7F80();
};

extern Deletable_00000001412B7F80* g_0000000141E10500;   // 0x0000000141E10500
extern Deletable_00000001412B7F80* g_0000000141F67E20;   // 0x0000000141F67E20
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_00000001412B7F80* g_0000000141E10508;   // 0x0000000141E10508
extern Deletable_00000001412B7F80* g_0000000141F67E08;   // 0x0000000141F67E08
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x00000001412B7F80
void sub_00000001412B7F80()
{
    delete g_0000000141E10500;
    delete g_0000000141F67E20;
    delete g_0000000141E10508;
    delete g_0000000141F67E08;
}
