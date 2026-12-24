// 0x000000014121F8B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014121F930
{
    virtual ~Deletable_000000014121F930();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014121F930* Invitation_default_instance_;   // 0x0000000141D21260
extern Deletable_000000014121F930* InvitationParams_default_instance_;   // 0x0000000141D21258
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Invitation_descriptor_;   // 0x0000000141E78A60
extern const ::google::protobuf::Descriptor* InvitationParams_descriptor_;   // 0x0000000141E78A68

void sub_000000014121F820(void* p1, void* p2);   // 0x000000014121F820
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014121F8B0
void* sub_000000014121F8B0(void* p1, void* p2)
{
    sub_000000014121F820(p1, p2);
    Deletable_000000014121F930* pFirst = Invitation_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
        pFirst = Invitation_default_instance_;
    }
    void* pFirstName = (void*)Invitation_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014121F930* pSecond = InvitationParams_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();
        pSecond = InvitationParams_default_instance_;
    }
    void* pSecondName = (void*)InvitationParams_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
