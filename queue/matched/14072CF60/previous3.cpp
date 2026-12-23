// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014072CF60
{
    virtual ~Deletable_000000014072CF60();
};

extern Deletable_000000014072CF60* BossKilled_default_instance_;   // 0x0000000141DDCDA8
extern Deletable_000000014072CF60* BossKilled_reflection_;   // 0x0000000141EF8328
extern Deletable_000000014072CF60* BossKilled_BossDetails_default_instance_;   // 0x0000000141DDCDB0
extern Deletable_000000014072CF60* BossKilled_BossDetails_reflection_;   // 0x0000000141EF8330

// 0x000000014072CF60
void sub_000000014072CF60()
{
    delete BossKilled_default_instance_;
    delete BossKilled_reflection_;
    delete BossKilled_BossDetails_default_instance_;
    delete BossKilled_BossDetails_reflection_;
}
