// 0x00000001406BD1E0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406BD260
{
    virtual ~Deletable_00000001406BD260();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406BD260* BossKilled_default_instance_;   // 0x0000000141CEDB98
extern Deletable_00000001406BD260* BossKilled_BossDetails_default_instance_;   // 0x0000000141CEDBA0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BossKilled_descriptor_;   // 0x0000000141E090D0
extern const ::google::protobuf::Descriptor* BossKilled_BossDetails_descriptor_;   // 0x0000000141E090B8

void sub_00000001406BD150(void* p1, void* p2);   // 0x00000001406BD150
void protobuf_AddDesc_game_boss_killed_2eproto();   // 0x00000001406BD2D0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406BD1E0
void* sub_00000001406BD1E0(void* p1, void* p2)
{
    sub_00000001406BD150(p1, p2);
    Deletable_00000001406BD260* pFirst = BossKilled_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_boss_killed_2eproto();
        pFirst = BossKilled_default_instance_;
    }
    void* pFirstName = (void*)BossKilled_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406BD260* pSecond = BossKilled_BossDetails_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_game_boss_killed_2eproto();
        pSecond = BossKilled_BossDetails_default_instance_;
    }
    void* pSecondName = (void*)BossKilled_BossDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
