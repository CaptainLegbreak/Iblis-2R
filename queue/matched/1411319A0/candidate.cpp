// Registers 22 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Message_141D208B8
{
    static Message* default_instance_;   // 0x0000000141D208B8
};
struct Message_141131E10;
extern Message_141131E10* g_0000000141D208A0;   // 0x0000000141D208A0
struct Message_141D208A8
{
    static Message* default_instance_;   // 0x0000000141D208A8
};
struct Message_141D208D8
{
    static Message* default_instance_;   // 0x0000000141D208D8
};
struct Message_141D208B0
{
    static Message* default_instance_;   // 0x0000000141D208B0
};
struct Default_141136E20
{
    static Default_141136E20* default_instance_;   // 0x0000000141D208E0
};
extern Message_141131E10* g_0000000141D208C8;   // 0x0000000141D208C8
extern Message_141131E10* g_0000000141D208F8;   // 0x0000000141D208F8
struct Message_141D208E8
{
    static Message* default_instance_;   // 0x0000000141D208E8
};
struct Message_141D20880
{
    static Message_141D20880* default_instance_;   // 0x0000000141D20880
};
struct Message_141D208F0
{
    static Message* default_instance_;   // 0x0000000141D208F0
};
extern Message_141131E10* g_0000000141D20910;   // 0x0000000141D20910
extern Message_141131E10* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141D20900
extern Message_141131E10* g_0000000141D208D0;   // 0x0000000141D208D0
struct Message_141D20890
{
    static Message* default_instance_;   // 0x0000000141D20890
};
struct Message_141D20908
{
    static Message* default_instance_;   // 0x0000000141D20908
};
struct Message_141D20920
{
    static Message* default_instance_;   // 0x0000000141D20920
};
struct Message_141D20928
{
    static Message* default_instance_;   // 0x0000000141D20928
};
struct Message_141D20888
{
    static Message* default_instance_;   // 0x0000000141D20888
};
struct Message_141D20898
{
    static Message* default_instance_;   // 0x0000000141D20898
};
struct Message_141D20918
{
    static Message* default_instance_;   // 0x0000000141D20918
};
struct Message_141D208C0
{
    static Message* default_instance_;   // 0x0000000141D208C0
};
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateSessionRequest_descriptor_;   // 0x0000000141E775E0
extern const ::google::protobuf::Descriptor* CreateSessionResponse_descriptor_;   // 0x0000000141E77670
extern const ::google::protobuf::Descriptor* UpdateSessionRequest_descriptor_;   // 0x0000000141E775F0
extern const ::google::protobuf::Descriptor* DestroySessionRequest_descriptor_;   // 0x0000000141E77558
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorRequest_descriptor_;   // 0x0000000141E77618
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorResponse_descriptor_;   // 0x0000000141E77678
extern const ::google::protobuf::Descriptor* MarkSessionsAliveRequest_descriptor_;   // 0x0000000141E77598
extern const ::google::protobuf::Descriptor* MarkSessionsAliveResponse_descriptor_;   // 0x0000000141E775A8
extern const ::google::protobuf::Descriptor* GetSessionStateRequest_descriptor_;   // 0x0000000141E77538
extern const ::google::protobuf::Descriptor* GetSessionStateResponse_descriptor_;   // 0x0000000141E775B0
extern const ::google::protobuf::Descriptor* GetSignedSessionStateRequest_descriptor_;   // 0x0000000141E77658
extern const ::google::protobuf::Descriptor* GetSignedSessionStateResponse_descriptor_;   // 0x0000000141E77568
extern const ::google::protobuf::Descriptor* RefreshSessionKeyRequest_descriptor_;   // 0x0000000141E77620
extern const ::google::protobuf::Descriptor* RefreshSessionKeyResponse_descriptor_;   // 0x0000000141E77688
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141E77590
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141E77610
extern const ::google::protobuf::Descriptor* SessionCreatedNotification_descriptor_;   // 0x0000000141E775A0
extern const ::google::protobuf::Descriptor* SessionDestroyedNotification_descriptor_;   // 0x0000000141E77650
extern const ::google::protobuf::Descriptor* SessionUpdatedNotification_descriptor_;   // 0x0000000141E77680
extern const ::google::protobuf::Descriptor* SessionGameTimeWarningNotification_descriptor_;   // 0x0000000141E77628
extern const ::google::protobuf::Descriptor* SessionQueueUpdatedNotification_descriptor_;   // 0x0000000141E77648
extern const ::google::protobuf::Descriptor* SessionQueueEndNotification_descriptor_;   // 0x0000000141E77570

void sub_0000000141131910(void* p1, void* p2);   // 0x0000000141131910
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411321F0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411319A0
void* sub_00000001411319A0(void* p1, void* p2)
{
    sub_0000000141131910(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141D208B8::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance0 = Message_141D208B8::default_instance_;
    }
    void* pName0 = (void*)CreateSessionRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = (void*)g_0000000141D208A0;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance1 = (void*)g_0000000141D208A0;
    }
    void* pName1 = (void*)CreateSessionResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = Message_141D208A8::default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance2 = Message_141D208A8::default_instance_;
    }
    void* pName2 = (void*)UpdateSessionRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = Message_141D208D8::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance3 = Message_141D208D8::default_instance_;
    }
    void* pName3 = (void*)DestroySessionRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = Message_141D208B0::default_instance_;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance4 = Message_141D208B0::default_instance_;
    }
    void* pName4 = (void*)GetSessionStateByBenefactorRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = Default_141136E20::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance5 = Default_141136E20::default_instance_;
    }
    void* pName5 = (void*)GetSessionStateByBenefactorResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = (void*)g_0000000141D208C8;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance6 = (void*)g_0000000141D208C8;
    }
    void* pName6 = (void*)MarkSessionsAliveRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = (void*)g_0000000141D208F8;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance7 = (void*)g_0000000141D208F8;
    }
    void* pName7 = (void*)MarkSessionsAliveResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = Message_141D208E8::default_instance_;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance8 = Message_141D208E8::default_instance_;
    }
    void* pName8 = (void*)GetSessionStateRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = Message_141D20880::default_instance_;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance9 = Message_141D20880::default_instance_;
    }
    void* pName9 = (void*)GetSessionStateResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = Message_141D208F0::default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance10 = Message_141D208F0::default_instance_;
    }
    void* pName10 = (void*)GetSignedSessionStateRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141D20910;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance11 = (void*)g_0000000141D20910;
    }
    void* pName11 = (void*)GetSignedSessionStateResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
    void* pInstance12 = (void*)RefreshSessionKeyRequest_default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance12 = (void*)RefreshSessionKeyRequest_default_instance_;
    }
    void* pName12 = (void*)RefreshSessionKeyRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName12, static_cast<Owned_1406A91E0*>(pInstance12));
    void* pInstance13 = (void*)g_0000000141D208D0;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance13 = (void*)g_0000000141D208D0;
    }
    void* pName13 = (void*)RefreshSessionKeyResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName13, static_cast<Owned_1406A91E0*>(pInstance13));
    void* pInstance14 = Message_141D20890::default_instance_;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance14 = Message_141D20890::default_instance_;
    }
    void* pName14 = (void*)GetGameSessionInfoRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName14, static_cast<Owned_1406A91E0*>(pInstance14));
    void* pInstance15 = Message_141D20908::default_instance_;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance15 = Message_141D20908::default_instance_;
    }
    void* pName15 = (void*)GetGameSessionInfoResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName15, static_cast<Owned_1406A91E0*>(pInstance15));
    void* pInstance16 = Message_141D20920::default_instance_;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance16 = Message_141D20920::default_instance_;
    }
    void* pName16 = (void*)SessionCreatedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName16, static_cast<Owned_1406A91E0*>(pInstance16));
    void* pInstance17 = Message_141D20928::default_instance_;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance17 = Message_141D20928::default_instance_;
    }
    void* pName17 = (void*)SessionDestroyedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName17, static_cast<Owned_1406A91E0*>(pInstance17));
    void* pInstance18 = Message_141D20888::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance18 = Message_141D20888::default_instance_;
    }
    void* pName18 = (void*)SessionUpdatedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName18, static_cast<Owned_1406A91E0*>(pInstance18));
    void* pInstance19 = Message_141D20898::default_instance_;
    if (!pInstance19)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance19 = Message_141D20898::default_instance_;
    }
    void* pName19 = (void*)SessionGameTimeWarningNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName19, static_cast<Owned_1406A91E0*>(pInstance19));
    void* pInstance20 = Message_141D20918::default_instance_;
    if (!pInstance20)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance20 = Message_141D20918::default_instance_;
    }
    void* pName20 = (void*)SessionQueueUpdatedNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName20, static_cast<Owned_1406A91E0*>(pInstance20));
    void* pInstance21 = Message_141D208C0::default_instance_;
    if (!pInstance21)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance21 = Message_141D208C0::default_instance_;
    }
    void* pName21 = (void*)SessionQueueEndNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName21, static_cast<Owned_1406A91E0*>(pInstance21));
}
