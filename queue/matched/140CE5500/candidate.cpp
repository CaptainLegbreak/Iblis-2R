// 0x0000000140CE5500  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140CE5580
{
    virtual ~Deletable_0000000140CE5580();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000140CE5580* PlayerActivityChanged_default_instance_;   // 0x0000000141CFC650
extern Deletable_0000000140CE5580* g_0000000141CFC658;   // 0x0000000141CFC658
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* PlayerActivityChanged_descriptor_;   // 0x0000000141E75A20
extern const ::google::protobuf::Descriptor* PlayerActivityChanged_SegmentDetails_descriptor_;   // 0x0000000141E75A18

void sub_0000000140CE5470(void* p1, void* p2);   // 0x0000000140CE5470
void protobuf_AddDesc_game_player_activity_changed_2eproto();   // 0x0000000140CE55F0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CE5500
void* sub_0000000140CE5500(void* p1, void* p2)
{
    sub_0000000140CE5470(p1, p2);
    Deletable_0000000140CE5580* pFirst = PlayerActivityChanged_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_player_activity_changed_2eproto();
        pFirst = PlayerActivityChanged_default_instance_;
    }
    void* pFirstName = (void*)PlayerActivityChanged_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000140CE5580* pSecond = g_0000000141CFC658;
    if (!pSecond)
    {
        protobuf_AddDesc_game_player_activity_changed_2eproto();
        pSecond = g_0000000141CFC658;
    }
    void* pSecondName = (void*)PlayerActivityChanged_SegmentDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
