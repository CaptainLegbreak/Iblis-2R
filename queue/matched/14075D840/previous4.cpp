// 0x000000014075D840  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014075D8C0
{
    virtual ~Deletable_000000014075D8C0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_000000014075D8C0* g_0000000141DDCEE0;   // 0x0000000141DDCEE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014075D8C0* AttackerState_default_instance_;   // 0x0000000141DDCED8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* UniqueBonusState_descriptor_;   // 0x0000000141EF8690
extern void* AttackerState_descriptor_;   // 0x0000000141EF8678

void sub_000000014075D7B0(void* p1, void* p2);   // 0x000000014075D7B0
void protobuf_AddDesc_common_attacker_state_2eproto();   // 0x000000014075D930
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014075D840
void* sub_000000014075D840(void* p1, void* p2)
{
    sub_000000014075D7B0(p1, p2);
    Deletable_000000014075D8C0* pFirst = g_0000000141DDCEE0;
    if (!pFirst)
    {
        protobuf_AddDesc_common_attacker_state_2eproto();
        pFirst = g_0000000141DDCEE0;
    }
    void* pFirstName = UniqueBonusState_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_000000014075D8C0* pSecond = AttackerState_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_common_attacker_state_2eproto();
        pSecond = AttackerState_default_instance_;
    }
    void* pSecondName = AttackerState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
