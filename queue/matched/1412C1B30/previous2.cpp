// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412C1B30
{
    virtual ~Deletable_00000001412C1B30();
};

extern Deletable_00000001412C1B30* g_0000000141E10578;   // 0x0000000141E10578
extern Deletable_00000001412C1B30* ChallengeExternalRequest_reflection_;   // 0x0000000141F67EF0
extern Deletable_00000001412C1B30* g_0000000141E10570;   // 0x0000000141E10570
extern Deletable_00000001412C1B30* ChallengeExternalResult_reflection_;   // 0x0000000141F67ED8

// 0x00000001412C1B30
void sub_00000001412C1B30()
{
    delete g_0000000141E10578;
    delete ChallengeExternalRequest_reflection_;
    delete g_0000000141E10570;
    delete ChallengeExternalResult_reflection_;
}
