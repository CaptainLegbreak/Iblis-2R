// 0x00000001406B5EB0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406B5F30
{
    virtual ~Deletable_00000001406B5F30();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406B5F30* ActUpdated_default_instance_;   // 0x0000000141CEDB68
extern Deletable_00000001406B5F30* g_0000000141CEDB70;   // 0x0000000141CEDB70
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ActUpdated_descriptor_;   // 0x0000000141E09030
extern const ::google::protobuf::Descriptor* ActUpdated_ActSessionDetails_descriptor_;   // 0x0000000141E09040

void sub_00000001406B5E20(void* p1, void* p2);   // 0x00000001406B5E20
void protobuf_AddDesc_game_act_updated_2eproto();   // 0x00000001406B5FA0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B5EB0
void* sub_00000001406B5EB0(void* p1, void* p2)
{
    sub_00000001406B5E20(p1, p2);
    Deletable_00000001406B5F30* pFirst = ActUpdated_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_act_updated_2eproto();
        pFirst = ActUpdated_default_instance_;
    }
    void* pFirstName = (void*)ActUpdated_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406B5F30* pSecond = g_0000000141CEDB70;
    if (!pSecond)
    {
        protobuf_AddDesc_game_act_updated_2eproto();
        pSecond = g_0000000141CEDB70;
    }
    void* pSecondName = (void*)ActUpdated_ActSessionDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
