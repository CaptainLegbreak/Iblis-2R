// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_00000001411CBE10
{
    virtual ~Deletable_00000001411CBE10();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

namespace FirstInstance_1411CBD60
{
    extern Deletable_00000001411CBE10* default_instance_;   // 0x0000000141D20F10
}
namespace SecondInstance_1411CBD60
{
    extern Deletable_00000001411CBE10* default_instance_;   // 0x0000000141D20F00
}
extern Deletable_00000001411CBE10* PublishRequest_default_instance_;   // 0x0000000141D20F08
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E78338
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E78310
extern const ::google::protobuf::Descriptor* PublishRequest_descriptor_;   // 0x0000000141E78328

void sub_00000001411CBCD0(void* p1, void* p2);   // 0x00000001411CBCD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();   // 0x00000001411CBEB0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411CBD60
void* sub_00000001411CBD60(void* p1, void* p2)
{
    sub_00000001411CBCD0(p1, p2);
    Deletable_00000001411CBE10* pFirst = FirstInstance_1411CBD60::default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pFirst = FirstInstance_1411CBD60::default_instance_;
    }
    void* pFirstName = (void*)SubscribeRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411CBE10* pSecond = SecondInstance_1411CBD60::default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pSecond = SecondInstance_1411CBD60::default_instance_;
    }
    void* pSecondName = (void*)UnsubscribeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_00000001411CBE10* pThird = PublishRequest_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pThird = PublishRequest_default_instance_;
    }
    void* pThirdName = (void*)PublishRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
