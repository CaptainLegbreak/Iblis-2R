// 0x00000001412294A0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000141229520
{
    virtual ~Deletable_0000000141229520();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141229520* SubscribeNotification_default_instance_;   // 0x0000000141D212A0
extern Deletable_0000000141229520* StateChangedNotification_default_instance_;   // 0x0000000141D212A8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeNotification_descriptor_;   // 0x0000000141E78B18
extern const ::google::protobuf::Descriptor* StateChangedNotification_descriptor_;   // 0x0000000141E78B20

void sub_0000000141229410(void* p1, void* p2);   // 0x0000000141229410
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();   // 0x0000000141229590
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001412294A0
void* sub_00000001412294A0(void* p1, void* p2)
{
    sub_0000000141229410(p1, p2);
    Deletable_0000000141229520* pFirst = SubscribeNotification_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();
        pFirst = SubscribeNotification_default_instance_;
    }
    void* pFirstName = (void*)SubscribeNotification_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141229520* pSecond = StateChangedNotification_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();
        pSecond = StateChangedNotification_default_instance_;
    }
    void* pSecondName = (void*)StateChangedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
