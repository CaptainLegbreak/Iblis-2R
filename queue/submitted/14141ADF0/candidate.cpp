// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014141ADF0
{
    virtual ~Deletable_000000014141ADF0();
};

extern Deletable_000000014141ADF0* g_0000000141E109D8;   // 0x0000000141E109D8
extern Deletable_000000014141ADF0* g_0000000141E109E0;   // 0x0000000141E109E0
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x000000014141ADF0
void sub_000000014141ADF0()
{
    delete g_0000000141E109D8;
    delete g_0000000141E109E0;
}
