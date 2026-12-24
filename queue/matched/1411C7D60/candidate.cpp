// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406A4420* g_0000000141D20EF0;   // 0x0000000141D20EF0
extern Deletable_00000001406A4420* g_0000000141D20EE0;   // 0x0000000141D20EE0
extern Deletable_00000001406A4420* g_0000000141D20EE8;   // 0x0000000141D20EE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* Notification_default_instance_;   // 0x0000000141D20ED8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UserDescription_descriptor_;   // 0x0000000141E782C8
extern const ::google::protobuf::Descriptor* Filter_descriptor_;   // 0x0000000141E782E0
extern const ::google::protobuf::Descriptor* SendNotificationOptions_descriptor_;   // 0x0000000141E782C0
extern const ::google::protobuf::Descriptor* Notification_descriptor_;   // 0x0000000141E782F0

void sub_00000001411C7CD0(void* p1, void* p2);   // 0x00000001411C7CD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();   // 0x00000001411C7F50
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411C7D60
void* sub_00000001411C7D60(void* p1, void* p2)
{
    sub_00000001411C7CD0(p1, p2);
    Deletable_00000001406A4420* pFirst = g_0000000141D20EF0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pFirst = g_0000000141D20EF0;
    }
    void* pFirstName = (void*)UserDescription_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406A4420* pSecond = g_0000000141D20EE0;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pSecond = g_0000000141D20EE0;
    }
    void* pSecondName = (void*)Filter_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_00000001406A4420* pThird = g_0000000141D20EE8;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pThird = g_0000000141D20EE8;
    }
    void* pThirdName = (void*)SendNotificationOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
    Deletable_00000001406A4420* pFourth = Notification_default_instance_;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pFourth = Notification_default_instance_;
    }
    void* pFourthName = (void*)Notification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pFourthName, reinterpret_cast<Owned_1406A91E0*>(pFourth));
}
