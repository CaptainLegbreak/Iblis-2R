// 0x00000001406BF860  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406BF8E0
{
    virtual ~Deletable_00000001406BF8E0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406BF8E0* PlayerDied_default_instance_;   // 0x0000000141CEDBA8
extern Deletable_00000001406BF8E0* g_0000000141CEDBB0;   // 0x0000000141CEDBB0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* PlayerDied_descriptor_;   // 0x0000000141E090F8
extern const ::google::protobuf::Descriptor* PlayerDied_PlayerDeathDetails_descriptor_;   // 0x0000000141E090F0

void sub_00000001406BF7D0(void* p1, void* p2);   // 0x00000001406BF7D0
void protobuf_AddDesc_game_player_died_2eproto();   // 0x00000001406BF950
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406BF860
void* sub_00000001406BF860(void* p1, void* p2)
{
    sub_00000001406BF7D0(p1, p2);
    Deletable_00000001406BF8E0* pFirst = PlayerDied_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_player_died_2eproto();
        pFirst = PlayerDied_default_instance_;
    }
    void* pFirstName = (void*)PlayerDied_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406BF8E0* pSecond = g_0000000141CEDBB0;
    if (!pSecond)
    {
        protobuf_AddDesc_game_player_died_2eproto();
        pSecond = g_0000000141CEDBB0;
    }
    void* pSecondName = (void*)PlayerDied_PlayerDeathDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
