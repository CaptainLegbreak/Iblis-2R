// 0x000000014072F560  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014072F5E0
{
    virtual ~Deletable_000000014072F5E0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_000000014072F5E0* PlayerDied_default_instance_;   // 0x0000000141DDCDB8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014072F5E0* g_0000000141DDCDC0;   // 0x0000000141DDCDC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* PlayerDied_descriptor_;   // 0x0000000141EF8360
extern void* PlayerDied_PlayerDeathDetails_descriptor_;   // 0x0000000141EF8358

void sub_000000014072F4D0(void* p1, void* p2);   // 0x000000014072F4D0
void protobuf_AddDesc_game_player_died_2eproto();   // 0x000000014072F650
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014072F560
void* sub_000000014072F560(void* p1, void* p2)
{
    sub_000000014072F4D0(p1, p2);
    Deletable_000000014072F5E0* pFirst = PlayerDied_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_player_died_2eproto();
        pFirst = PlayerDied_default_instance_;
    }
    void* pFirstName = PlayerDied_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_000000014072F5E0* pSecond = g_0000000141DDCDC0;
    if (!pSecond)
    {
        protobuf_AddDesc_game_player_died_2eproto();
        pSecond = g_0000000141DDCDC0;
    }
    void* pSecondName = PlayerDied_PlayerDeathDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
