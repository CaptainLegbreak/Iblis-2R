// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014132E700
{
    virtual ~Deletable_000000014132E700();
};

extern Deletable_000000014132E700* g_0000000141D213E8;   // 0x0000000141D213E8
extern Deletable_000000014132E700* g_0000000141D213F8;   // 0x0000000141D213F8
extern Deletable_000000014132E700* g_0000000141D21400;   // 0x0000000141D21400
// iblis: differs used here through its own type; the other unit only handles the pointer
extern Deletable_000000014132E700* g_0000000141D213F0;   // 0x0000000141D213F0

// 0x000000014132E700
void sub_000000014132E700()
{
    delete g_0000000141D213E8;
    delete g_0000000141D213F8;
    delete g_0000000141D21400;
    delete g_0000000141D213F0;
}
