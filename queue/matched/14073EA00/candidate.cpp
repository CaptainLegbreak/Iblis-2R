// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014073EA00
{
    virtual ~Deletable_000000014073EA00();
};

extern Deletable_000000014073EA00* Level_default_instance_;   // 0x0000000141DDCE10
extern Deletable_000000014073EA00* Level_reflection_;   // 0x0000000141EF8448
extern Deletable_000000014073EA00* GameContext_default_instance_;   // 0x0000000141DDCE18
extern Deletable_000000014073EA00* GameContext_reflection_;   // 0x0000000141EF8450

// 0x000000014073EA00
void sub_000000014073EA00()
{
    delete Level_default_instance_;
    delete Level_reflection_;
    delete GameContext_default_instance_;
    delete GameContext_reflection_;
}
