// 0x00000001406B9C00  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406B9C80
{
    virtual ~Deletable_00000001406B9C80();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406B9C80* GameEnded_default_instance_;   // 0x0000000141CEDB80
extern Deletable_00000001406B9C80* g_0000000141CEDB88;   // 0x0000000141CEDB88
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameEnded_descriptor_;   // 0x0000000141E09090
extern const ::google::protobuf::Descriptor* GameEnded_GameSessionDetails_descriptor_;   // 0x0000000141E09070

void sub_00000001406B9B70(void* p1, void* p2);   // 0x00000001406B9B70
void protobuf_AddDesc_game_ended_2eproto();   // 0x00000001406B9CF0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B9C00
void* sub_00000001406B9C00(void* p1, void* p2)
{
    sub_00000001406B9B70(p1, p2);
    Deletable_00000001406B9C80* pFirst = GameEnded_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_ended_2eproto();
        pFirst = GameEnded_default_instance_;
    }
    void* pFirstName = (void*)GameEnded_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406B9C80* pSecond = g_0000000141CEDB88;
    if (!pSecond)
    {
        protobuf_AddDesc_game_ended_2eproto();
        pSecond = g_0000000141CEDB88;
    }
    void* pSecondName = (void*)GameEnded_GameSessionDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
