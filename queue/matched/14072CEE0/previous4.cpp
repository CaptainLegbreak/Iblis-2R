// 0x000000014072CEE0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014072CF60
{
    virtual ~Deletable_000000014072CF60();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_000000014072CF60* BossKilled_default_instance_;   // 0x0000000141DDCDA8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014072CF60* BossKilled_BossDetails_default_instance_;   // 0x0000000141DDCDB0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* BossKilled_descriptor_;   // 0x0000000141EF8338
extern void* BossKilled_BossDetails_descriptor_;   // 0x0000000141EF8320

void sub_000000014072CE50(void* p1, void* p2);   // 0x000000014072CE50
void protobuf_AddDesc_game_boss_killed_2eproto();   // 0x000000014072CFD0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014072CEE0
void* sub_000000014072CEE0(void* p1, void* p2)
{
    sub_000000014072CE50(p1, p2);
    Deletable_000000014072CF60* pFirst = BossKilled_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_boss_killed_2eproto();
        pFirst = BossKilled_default_instance_;
    }
    void* pFirstName = BossKilled_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_000000014072CF60* pSecond = BossKilled_BossDetails_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_game_boss_killed_2eproto();
        pSecond = BossKilled_BossDetails_default_instance_;
    }
    void* pSecondName = BossKilled_BossDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
