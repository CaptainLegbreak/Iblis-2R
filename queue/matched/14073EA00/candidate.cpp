// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014073EA00
{
    virtual ~Deletable_000000014073EA00();
};

extern Deletable_000000014073EA00* Level_default_instance_;   // 0x0000000141DDCE10
extern Deletable_000000014073EA00* g_0000000141EF8448;   // 0x0000000141EF8448
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer
extern Deletable_000000014073EA00* GameContext_default_instance_;   // 0x0000000141DDCE18
extern Deletable_000000014073EA00* g_0000000141EF8450;   // 0x0000000141EF8450
// iblis: differs deleted here through its virtual destructor; the other unit only handles the pointer

// 0x000000014073EA00
void sub_000000014073EA00()
{
    delete Level_default_instance_;
    delete g_0000000141EF8448;
    delete GameContext_default_instance_;
    delete g_0000000141EF8450;
}
