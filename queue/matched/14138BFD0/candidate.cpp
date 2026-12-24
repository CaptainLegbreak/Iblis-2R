// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014138BFD0
{
    virtual ~Deletable_000000014138BFD0();
};

extern Deletable_000000014138BFD0* g_0000000141D217C8;   // 0x0000000141D217C8
extern Deletable_000000014138BFD0* g_0000000141D217D0;   // 0x0000000141D217D0
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x000000014138BFD0
void sub_000000014138BFD0()
{
    delete g_0000000141D217C8;
    delete g_0000000141D217D0;
}
