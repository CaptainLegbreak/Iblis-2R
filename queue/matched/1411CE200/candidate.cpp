// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_00000001411CE2F0
{
    virtual ~Deletable_00000001411CE2F0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411CE2F0* Target_default_instance_;   // 0x0000000141D20F28
extern Deletable_00000001411CE2F0* TargetIdentity_default_instance_;   // 0x0000000141D20F30
extern Deletable_00000001411CE2F0* Subscription_default_instance_;   // 0x0000000141D20F20
extern Deletable_00000001411CE2F0* Notification_default_instance_;   // 0x0000000141D20F18
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Target_descriptor_;   // 0x0000000141E78370
extern const ::google::protobuf::Descriptor* TargetIdentity_descriptor_;   // 0x0000000141E78348
extern const ::google::protobuf::Descriptor* Subscription_descriptor_;   // 0x0000000141E78368
extern const ::google::protobuf::Descriptor* Notification_descriptor_;   // 0x0000000141E78388

void sub_00000001411CE170(void* p1, void* p2);   // 0x00000001411CE170
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();   // 0x00000001411CE3B0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411CE200
void* sub_00000001411CE200(void* p1, void* p2)
{
    sub_00000001411CE170(p1, p2);
    Deletable_00000001411CE2F0* pFirst = Target_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pFirst = Target_default_instance_;
    }
    void* pFirstName = (void*)Target_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411CE2F0* pSecond = TargetIdentity_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pSecond = TargetIdentity_default_instance_;
    }
    void* pSecondName = (void*)TargetIdentity_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_00000001411CE2F0* pThird = Subscription_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pThird = Subscription_default_instance_;
    }
    void* pThirdName = (void*)Subscription_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
    Deletable_00000001411CE2F0* pFourth = Notification_default_instance_;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pFourth = Notification_default_instance_;
    }
    void* pFourthName = (void*)Notification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pFourthName, reinterpret_cast<Owned_1406A91E0*>(pFourth));
}
