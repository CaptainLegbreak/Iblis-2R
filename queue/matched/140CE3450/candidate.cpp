// 0x0000000140CE3450  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140CE34D0
{
    virtual ~Deletable_0000000140CE34D0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000140CE34D0* CompletedRespec_default_instance_;   // 0x0000000141CFC648
extern Deletable_0000000140CE34D0* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141CFC640
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CompletedRespec_descriptor_;   // 0x0000000141E75A08
extern const ::google::protobuf::Descriptor* CompletedRespec_RespecDetails_descriptor_;   // 0x0000000141E759F8

void sub_0000000140CE33C0(void* p1, void* p2);   // 0x0000000140CE33C0
void protobuf_AddDesc_game_completed_respec_2eproto();   // 0x0000000140CE3540
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CE3450
void* sub_0000000140CE3450(void* p1, void* p2)
{
    sub_0000000140CE33C0(p1, p2);
    Deletable_0000000140CE34D0* pFirst = CompletedRespec_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_completed_respec_2eproto();
        pFirst = CompletedRespec_default_instance_;
    }
    void* pFirstName = (void*)CompletedRespec_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000140CE34D0* pSecond = CompletedRespec_RespecDetails_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_game_completed_respec_2eproto();
        pSecond = CompletedRespec_RespecDetails_default_instance_;
    }
    void* pSecondName = (void*)CompletedRespec_RespecDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
