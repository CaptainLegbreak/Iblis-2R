// 0x000000014073E980  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141DDCE10;   // 0x0000000141DDCE10
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141DDCE18;   // 0x0000000141DDCE18
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Level_descriptor_;   // 0x0000000141EF8438
extern void* GameContext_descriptor_;   // 0x0000000141EF8458

void sub_000000014073E8F0(void* p1, void* p2);   // 0x000000014073E8F0
void protobuf_AddDesc_common_game_context_2eproto();   // 0x000000014073EA70
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014073E980
void* sub_000000014073E980(void* p1, void* p2)
{
    sub_000000014073E8F0(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141DDCE10;
    if (!pFirst)
    {
        protobuf_AddDesc_common_game_context_2eproto();
        pFirst = g_0000000141DDCE10;
    }
    void* pFirstName = Level_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141DDCE18;
    if (!pSecond)
    {
        protobuf_AddDesc_common_game_context_2eproto();
        pSecond = g_0000000141DDCE18;
    }
    void* pSecondName = GameContext_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
