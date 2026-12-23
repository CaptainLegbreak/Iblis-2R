// 0x0000000140729900  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140729980
{
    virtual ~Deletable_0000000140729980();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140729980* GameEnded_default_instance_;   // 0x0000000141DDCD90
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140729980* g_0000000141DDCD98;   // 0x0000000141DDCD98
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* GameEnded_descriptor_;   // 0x0000000141EF82F8
extern void* GameEnded_GameSessionDetails_descriptor_;   // 0x0000000141EF82D8

void sub_0000000140729870(void* p1, void* p2);   // 0x0000000140729870
void protobuf_AddDesc_game_ended_2eproto();   // 0x00000001407299F0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140729900
void* sub_0000000140729900(void* p1, void* p2)
{
    sub_0000000140729870(p1, p2);
    Deletable_0000000140729980* pFirst = GameEnded_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_ended_2eproto();
        pFirst = GameEnded_default_instance_;
    }
    void* pFirstName = GameEnded_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140729980* pSecond = g_0000000141DDCD98;
    if (!pSecond)
    {
        protobuf_AddDesc_game_ended_2eproto();
        pSecond = g_0000000141DDCD98;
    }
    void* pSecondName = GameEnded_GameSessionDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
