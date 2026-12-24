// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000141206720
{
    virtual ~Deletable_0000000141206720();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141206720* LogonCompleteNotification_default_instance_;   // 0x0000000141D21158
extern Deletable_0000000141206720* LogonQueueUpdateNotification_default_instance_;   // 0x0000000141D21160
extern Deletable_0000000141206720* g_0000000141D21168;   // 0x0000000141D21168
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonCompleteNotification_descriptor_;   // 0x0000000141E78848
extern const ::google::protobuf::Descriptor* LogonQueueUpdateNotification_descriptor_;   // 0x0000000141E78878
extern const ::google::protobuf::Descriptor* ExternalChallengeNotification_descriptor_;   // 0x0000000141E78850

void sub_00000001412065E0(void* p1, void* p2);   // 0x00000001412065E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();   // 0x00000001412067C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141206670
void* sub_0000000141206670(void* p1, void* p2)
{
    sub_00000001412065E0(p1, p2);
    Deletable_0000000141206720* pFirst = LogonCompleteNotification_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pFirst = LogonCompleteNotification_default_instance_;
    }
    void* pFirstName = (void*)LogonCompleteNotification_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141206720* pSecond = LogonQueueUpdateNotification_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pSecond = LogonQueueUpdateNotification_default_instance_;
    }
    void* pSecondName = (void*)LogonQueueUpdateNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_0000000141206720* pThird = g_0000000141D21168;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_listener_2eproto();
        pThird = g_0000000141D21168;
    }
    void* pThirdName = (void*)ExternalChallengeNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
