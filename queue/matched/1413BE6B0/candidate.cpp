// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413BE6B0
{
    virtual ~Deletable_00000001413BE6B0();
};

extern Deletable_00000001413BE6B0* g_0000000141E10630;   // 0x0000000141E10630
extern Deletable_00000001413BE6B0* TerrorZonesEnabledPerDifficulty_default_instance_;   // 0x0000000141E10628
extern Deletable_00000001413BE6B0* TerrorZonesEnabledPerGameMode_default_instance_;   // 0x0000000141E10618
extern Deletable_00000001413BE6B0* g_0000000141E10620;   // 0x0000000141E10620
// iblis: differs used here through its own type; the other unit only handles the pointer

// 0x00000001413BE6B0
void sub_00000001413BE6B0()
{
    delete g_0000000141E10630;
    delete TerrorZonesEnabledPerDifficulty_default_instance_;
    delete TerrorZonesEnabledPerGameMode_default_instance_;
    delete g_0000000141E10620;
}
