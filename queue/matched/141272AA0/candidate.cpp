// Registers 12 generated messages' default instances by name, building them on first use.

struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Message_141E102B8
{
    static Message_141E102B8* default_instance_;   // 0x0000000141E102B8
};
struct Owner_141274DA0
{
    static Owner_141274DA0* default_instance_;   // 0x0000000141E10298
};
struct Message_141272D20;
extern Message_141272D20* g_0000000141E10280;   // 0x0000000141E10280
struct Parent_1412764C0
{
    static Parent_1412764C0* default_instance_;   // 0x0000000141E10278
};
extern Message_141272D20* g_0000000141E102D0;   // 0x0000000141E102D0
extern Message_141272D20* g_0000000141E102A8;   // 0x0000000141E102A8
extern Message_141272D20* g_0000000141E102A0;   // 0x0000000141E102A0
struct Defaults_141278670
{
    static Defaults_141278670* default_instance_;   // 0x0000000141E10290
};
extern Message_141272D20* g_0000000141E102C8;   // 0x0000000141E102C8
extern Message_141272D20* g_0000000141E10288;   // 0x0000000141E10288
extern Message_141272D20* g_0000000141E102B0;   // 0x0000000141E102B0
extern Message_141272D20* g_0000000141E102C0;   // 0x0000000141E102C0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ClientSdkVersionInfo_descriptor_;   // 0x0000000141F678B8
extern const ::google::protobuf::Descriptor* ConnectRequest_descriptor_;   // 0x0000000141F678A8
extern const ::google::protobuf::Descriptor* ConnectionMeteringContentHandles_descriptor_;   // 0x0000000141F678E0
extern const ::google::protobuf::Descriptor* ConnectResponse_descriptor_;   // 0x0000000141F678E8
extern const ::google::protobuf::Descriptor* BoundService_descriptor_;   // 0x0000000141F67888
extern const ::google::protobuf::Descriptor* BindRequest_descriptor_;   // 0x0000000141F67878
extern const ::google::protobuf::Descriptor* BindResponse_descriptor_;   // 0x0000000141F67910
extern const ::google::protobuf::Descriptor* EchoRequest_descriptor_;   // 0x0000000141F678F8
extern const ::google::protobuf::Descriptor* EchoResponse_descriptor_;   // 0x0000000141F67870
extern const ::google::protobuf::Descriptor* DisconnectRequest_descriptor_;   // 0x0000000141F67898
extern const ::google::protobuf::Descriptor* DisconnectNotification_descriptor_;   // 0x0000000141F67918
extern const ::google::protobuf::Descriptor* EncryptRequest_descriptor_;   // 0x0000000141F67900

void sub_0000000141272A10(void* p1, void* p2);   // 0x0000000141272A10
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();   // 0x0000000141272F40
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141272AA0
void* sub_0000000141272AA0(void* p1, void* p2)
{
    sub_0000000141272A10(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141E102B8::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance0 = Message_141E102B8::default_instance_;
    }
    void* pName0 = (void*)ClientSdkVersionInfo_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName0, static_cast<Owned_140718EE0*>(pInstance0));
    void* pInstance1 = Owner_141274DA0::default_instance_;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance1 = Owner_141274DA0::default_instance_;
    }
    void* pName1 = (void*)ConnectRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName1, static_cast<Owned_140718EE0*>(pInstance1));
    void* pInstance2 = (void*)g_0000000141E10280;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance2 = (void*)g_0000000141E10280;
    }
    void* pName2 = (void*)ConnectionMeteringContentHandles_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName2, static_cast<Owned_140718EE0*>(pInstance2));
    void* pInstance3 = Parent_1412764C0::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance3 = Parent_1412764C0::default_instance_;
    }
    void* pName3 = (void*)ConnectResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName3, static_cast<Owned_140718EE0*>(pInstance3));
    void* pInstance4 = (void*)g_0000000141E102D0;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance4 = (void*)g_0000000141E102D0;
    }
    void* pName4 = (void*)BoundService_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName4, static_cast<Owned_140718EE0*>(pInstance4));
    void* pInstance5 = (void*)g_0000000141E102A8;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance5 = (void*)g_0000000141E102A8;
    }
    void* pName5 = (void*)BindRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName5, static_cast<Owned_140718EE0*>(pInstance5));
    void* pInstance6 = (void*)g_0000000141E102A0;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance6 = (void*)g_0000000141E102A0;
    }
    void* pName6 = (void*)BindResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName6, static_cast<Owned_140718EE0*>(pInstance6));
    void* pInstance7 = Defaults_141278670::default_instance_;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance7 = Defaults_141278670::default_instance_;
    }
    void* pName7 = (void*)EchoRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName7, static_cast<Owned_140718EE0*>(pInstance7));
    void* pInstance8 = (void*)g_0000000141E102C8;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance8 = (void*)g_0000000141E102C8;
    }
    void* pName8 = (void*)EchoResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName8, static_cast<Owned_140718EE0*>(pInstance8));
    void* pInstance9 = (void*)g_0000000141E10288;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance9 = (void*)g_0000000141E10288;
    }
    void* pName9 = (void*)DisconnectRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName9, static_cast<Owned_140718EE0*>(pInstance9));
    void* pInstance10 = (void*)g_0000000141E102B0;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance10 = (void*)g_0000000141E102B0;
    }
    void* pName10 = (void*)DisconnectNotification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName10, static_cast<Owned_140718EE0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141E102C0;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance11 = (void*)g_0000000141E102C0;
    }
    void* pName11 = (void*)EncryptRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName11, static_cast<Owned_140718EE0*>(pInstance11));
}
