// Registers 22 generated messages' default instances by name, building them on first use.

struct Message;
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Message_141E0FAD0
{
    static Message* default_instance_;   // 0x0000000141E0FAD0
};
struct Message_1411B64D0;
extern Message_1411B64D0* g_0000000141E0FAB0;   // 0x0000000141E0FAB0
struct Message_141E0FAB8
{
    static Message* default_instance_;   // 0x0000000141E0FAB8
};
struct Message_141E0FAE8
{
    static Message* default_instance_;   // 0x0000000141E0FAE8
};
struct Message_141E0FAC8
{
    static Message* default_instance_;   // 0x0000000141E0FAC8
};
struct Default_1411BB4E0
{
    static Default_1411BB4E0* default_instance_;   // 0x0000000141E0FB20
};
extern Message_1411B64D0* g_0000000141E0FAD8;   // 0x0000000141E0FAD8
extern Message_1411B64D0* g_0000000141E0FB30;   // 0x0000000141E0FB30
struct Message_141E0FB18
{
    static Message* default_instance_;   // 0x0000000141E0FB18
};
struct Message_141E0FAA8
{
    static Message_141E0FAA8* default_instance_;   // 0x0000000141E0FAA8
};
struct Message_141E0FB28
{
    static Message* default_instance_;   // 0x0000000141E0FB28
};
extern Message_1411B64D0* g_0000000141E0FB08;   // 0x0000000141E0FB08
extern Message_1411B64D0* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141E0FB00
extern Message_1411B64D0* g_0000000141E0FAF0;   // 0x0000000141E0FAF0
struct Message_141E0FB40
{
    static Message* default_instance_;   // 0x0000000141E0FB40
};
struct Message_141E0FAF8
{
    static Message* default_instance_;   // 0x0000000141E0FAF8
};
struct Message_141E0FB50
{
    static Message* default_instance_;   // 0x0000000141E0FB50
};
struct Message_141E0FB48
{
    static Message* default_instance_;   // 0x0000000141E0FB48
};
struct Message_141E0FB38
{
    static Message* default_instance_;   // 0x0000000141E0FB38
};
struct Message_141E0FAC0
{
    static Message* default_instance_;   // 0x0000000141E0FAC0
};
struct Message_141E0FB10
{
    static Message* default_instance_;   // 0x0000000141E0FB10
};
struct Message_141E0FAE0
{
    static Message* default_instance_;   // 0x0000000141E0FAE0
};
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateSessionRequest_descriptor_;   // 0x0000000141F66850
extern const ::google::protobuf::Descriptor* CreateSessionResponse_descriptor_;   // 0x0000000141F668E0
extern const ::google::protobuf::Descriptor* UpdateSessionRequest_descriptor_;   // 0x0000000141F66860
extern const ::google::protobuf::Descriptor* DestroySessionRequest_descriptor_;   // 0x0000000141F667C8
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorRequest_descriptor_;   // 0x0000000141F66888
extern const ::google::protobuf::Descriptor* GetSessionStateByBenefactorResponse_descriptor_;   // 0x0000000141F668E8
extern const ::google::protobuf::Descriptor* MarkSessionsAliveRequest_descriptor_;   // 0x0000000141F66808
extern const ::google::protobuf::Descriptor* MarkSessionsAliveResponse_descriptor_;   // 0x0000000141F66818
extern const ::google::protobuf::Descriptor* GetSessionStateRequest_descriptor_;   // 0x0000000141F667A8
extern const ::google::protobuf::Descriptor* GetSessionStateResponse_descriptor_;   // 0x0000000141F66820
extern const ::google::protobuf::Descriptor* GetSignedSessionStateRequest_descriptor_;   // 0x0000000141F668C8
extern const ::google::protobuf::Descriptor* GetSignedSessionStateResponse_descriptor_;   // 0x0000000141F667D8
extern const ::google::protobuf::Descriptor* RefreshSessionKeyRequest_descriptor_;   // 0x0000000141F66890
extern const ::google::protobuf::Descriptor* RefreshSessionKeyResponse_descriptor_;   // 0x0000000141F668F8
extern const ::google::protobuf::Descriptor* GetGameSessionInfoRequest_descriptor_;   // 0x0000000141F66800
extern const ::google::protobuf::Descriptor* GetGameSessionInfoResponse_descriptor_;   // 0x0000000141F66880
extern const ::google::protobuf::Descriptor* SessionCreatedNotification_descriptor_;   // 0x0000000141F66810
extern const ::google::protobuf::Descriptor* SessionDestroyedNotification_descriptor_;   // 0x0000000141F668C0
extern const ::google::protobuf::Descriptor* SessionUpdatedNotification_descriptor_;   // 0x0000000141F668F0
extern const ::google::protobuf::Descriptor* SessionGameTimeWarningNotification_descriptor_;   // 0x0000000141F66898
extern const ::google::protobuf::Descriptor* SessionQueueUpdatedNotification_descriptor_;   // 0x0000000141F668B8
extern const ::google::protobuf::Descriptor* SessionQueueEndNotification_descriptor_;   // 0x0000000141F667E0

void sub_00000001411B5FD0(void* p1, void* p2);   // 0x00000001411B5FD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();   // 0x00000001411B68B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411B6060
void* sub_00000001411B6060(void* p1, void* p2)
{
    sub_00000001411B5FD0(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141E0FAD0::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance0 = Message_141E0FAD0::default_instance_;
    }
    void* pName0 = (void*)CreateSessionRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = (void*)g_0000000141E0FAB0;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance1 = (void*)g_0000000141E0FAB0;
    }
    void* pName1 = (void*)CreateSessionResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = Message_141E0FAB8::default_instance_;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance2 = Message_141E0FAB8::default_instance_;
    }
    void* pName2 = (void*)UpdateSessionRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = Message_141E0FAE8::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance3 = Message_141E0FAE8::default_instance_;
    }
    void* pName3 = (void*)DestroySessionRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = Message_141E0FAC8::default_instance_;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance4 = Message_141E0FAC8::default_instance_;
    }
    void* pName4 = (void*)GetSessionStateByBenefactorRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = Default_1411BB4E0::default_instance_;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance5 = Default_1411BB4E0::default_instance_;
    }
    void* pName5 = (void*)GetSessionStateByBenefactorResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = (void*)g_0000000141E0FAD8;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance6 = (void*)g_0000000141E0FAD8;
    }
    void* pName6 = (void*)MarkSessionsAliveRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = (void*)g_0000000141E0FB30;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance7 = (void*)g_0000000141E0FB30;
    }
    void* pName7 = (void*)MarkSessionsAliveResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = Message_141E0FB18::default_instance_;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance8 = Message_141E0FB18::default_instance_;
    }
    void* pName8 = (void*)GetSessionStateRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = Message_141E0FAA8::default_instance_;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance9 = Message_141E0FAA8::default_instance_;
    }
    void* pName9 = (void*)GetSessionStateResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = Message_141E0FB28::default_instance_;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance10 = Message_141E0FB28::default_instance_;
    }
    void* pName10 = (void*)GetSignedSessionStateRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141E0FB08;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance11 = (void*)g_0000000141E0FB08;
    }
    void* pName11 = (void*)GetSignedSessionStateResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
    void* pInstance12 = (void*)RefreshSessionKeyRequest_default_instance_;
    if (!pInstance12)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance12 = (void*)RefreshSessionKeyRequest_default_instance_;
    }
    void* pName12 = (void*)RefreshSessionKeyRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName12, static_cast<Owned_140718EE0*>(pInstance12));
    void* pInstance13 = (void*)g_0000000141E0FAF0;
    if (!pInstance13)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance13 = (void*)g_0000000141E0FAF0;
    }
    void* pName13 = (void*)RefreshSessionKeyResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName13, static_cast<Owned_140718EE0*>(pInstance13));
    void* pInstance14 = Message_141E0FB40::default_instance_;
    if (!pInstance14)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance14 = Message_141E0FB40::default_instance_;
    }
    void* pName14 = (void*)GetGameSessionInfoRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName14, static_cast<Owned_140718EE0*>(pInstance14));
    void* pInstance15 = Message_141E0FAF8::default_instance_;
    if (!pInstance15)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance15 = Message_141E0FAF8::default_instance_;
    }
    void* pName15 = (void*)GetGameSessionInfoResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName15, static_cast<Owned_140718EE0*>(pInstance15));
    void* pInstance16 = Message_141E0FB50::default_instance_;
    if (!pInstance16)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance16 = Message_141E0FB50::default_instance_;
    }
    void* pName16 = (void*)SessionCreatedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName16, static_cast<Owned_140718EE0*>(pInstance16));
    void* pInstance17 = Message_141E0FB48::default_instance_;
    if (!pInstance17)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance17 = Message_141E0FB48::default_instance_;
    }
    void* pName17 = (void*)SessionDestroyedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName17, static_cast<Owned_140718EE0*>(pInstance17));
    void* pInstance18 = Message_141E0FB38::default_instance_;
    if (!pInstance18)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance18 = Message_141E0FB38::default_instance_;
    }
    void* pName18 = (void*)SessionUpdatedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName18, static_cast<Owned_140718EE0*>(pInstance18));
    void* pInstance19 = Message_141E0FAC0::default_instance_;
    if (!pInstance19)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance19 = Message_141E0FAC0::default_instance_;
    }
    void* pName19 = (void*)SessionGameTimeWarningNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName19, static_cast<Owned_140718EE0*>(pInstance19));
    void* pInstance20 = Message_141E0FB10::default_instance_;
    if (!pInstance20)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance20 = Message_141E0FB10::default_instance_;
    }
    void* pName20 = (void*)SessionQueueUpdatedNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName20, static_cast<Owned_140718EE0*>(pInstance20));
    void* pInstance21 = Message_141E0FAE0::default_instance_;
    if (!pInstance21)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_service_2eproto();
        pInstance21 = Message_141E0FAE0::default_instance_;
    }
    void* pName21 = (void*)SessionQueueEndNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName21, static_cast<Owned_140718EE0*>(pInstance21));
}
