// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_00000001412507B0
{
    virtual ~Deletable_00000001412507B0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

namespace FirstInstance_141250700
{
    extern Deletable_00000001412507B0* default_instance_;   // 0x0000000141E10138
}
namespace SecondInstance_141250700
{
    extern Deletable_00000001412507B0* default_instance_;   // 0x0000000141E10128
}
extern Deletable_00000001412507B0* PublishRequest_default_instance_;   // 0x0000000141E10130
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F675A8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67580
extern const ::google::protobuf::Descriptor* PublishRequest_descriptor_;   // 0x0000000141F67598

void sub_0000000141250670(void* p1, void* p2);   // 0x0000000141250670
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();   // 0x0000000141250850
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141250700
void* sub_0000000141250700(void* p1, void* p2)
{
    sub_0000000141250670(p1, p2);
    Deletable_00000001412507B0* pFirst = FirstInstance_141250700::default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pFirst = FirstInstance_141250700::default_instance_;
    }
    void* pFirstName = (void*)SubscribeRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412507B0* pSecond = SecondInstance_141250700::default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pSecond = SecondInstance_141250700::default_instance_;
    }
    void* pSecondName = (void*)UnsubscribeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_00000001412507B0* pThird = PublishRequest_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_service_2eproto();
        pThird = PublishRequest_default_instance_;
    }
    void* pThirdName = (void*)PublishRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
