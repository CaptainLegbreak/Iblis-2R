// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141330320
{
    virtual ~Deletable_0000000141330320();
};

extern Deletable_0000000141330320* g_0000000141D21408;   // 0x0000000141D21408
extern Deletable_0000000141330320* TerrorZonesEnabledPerDifficulty_default_instance_;   // 0x0000000141D21420
extern Deletable_0000000141330320* TerrorZonesEnabledPerGameMode_default_instance_;   // 0x0000000141D21418
extern Deletable_0000000141330320* g_0000000141D21410;   // 0x0000000141D21410
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x0000000141330320
void sub_0000000141330320()
{
    delete g_0000000141D21408;
    delete TerrorZonesEnabledPerDifficulty_default_instance_;
    delete TerrorZonesEnabledPerGameMode_default_instance_;
    delete g_0000000141D21410;
}
