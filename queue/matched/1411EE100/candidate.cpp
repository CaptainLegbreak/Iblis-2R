// Registers 12 generated messages' default instances by name, building them on first use.

struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Message_141D21098
{
    static Message_141D21098* default_instance_;   // 0x0000000141D21098
};
struct Owner_1411F0400
{
    static Owner_1411F0400* default_instance_;   // 0x0000000141D210A0
};
struct Message_1411EE380;
extern Message_1411EE380* g_0000000141D21068;   // 0x0000000141D21068
struct Parent_1411F1B20
{
    static Parent_1411F1B20* default_instance_;   // 0x0000000141D210A8
};
extern Message_1411EE380* g_0000000141D21080;   // 0x0000000141D21080
extern Message_1411EE380* g_0000000141D21060;   // 0x0000000141D21060
extern Message_1411EE380* g_0000000141D21058;   // 0x0000000141D21058
struct Defaults_1411F3C60
{
    static Defaults_1411F3C60* default_instance_;   // 0x0000000141D21078
};
extern Message_1411EE380* g_0000000141D21090;   // 0x0000000141D21090
extern Message_1411EE380* g_0000000141D21070;   // 0x0000000141D21070
extern Message_1411EE380* g_0000000141D21050;   // 0x0000000141D21050
extern Message_1411EE380* g_0000000141D21088;   // 0x0000000141D21088
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ClientSdkVersionInfo_descriptor_;   // 0x0000000141E78648
extern const ::google::protobuf::Descriptor* ConnectRequest_descriptor_;   // 0x0000000141E78638
extern const ::google::protobuf::Descriptor* ConnectionMeteringContentHandles_descriptor_;   // 0x0000000141E78670
extern const ::google::protobuf::Descriptor* ConnectResponse_descriptor_;   // 0x0000000141E78678
extern const ::google::protobuf::Descriptor* BoundService_descriptor_;   // 0x0000000141E78618
extern const ::google::protobuf::Descriptor* BindRequest_descriptor_;   // 0x0000000141E78608
extern const ::google::protobuf::Descriptor* BindResponse_descriptor_;   // 0x0000000141E786A0
extern const ::google::protobuf::Descriptor* EchoRequest_descriptor_;   // 0x0000000141E78688
extern const ::google::protobuf::Descriptor* EchoResponse_descriptor_;   // 0x0000000141E78600
extern const ::google::protobuf::Descriptor* DisconnectRequest_descriptor_;   // 0x0000000141E78628
extern const ::google::protobuf::Descriptor* DisconnectNotification_descriptor_;   // 0x0000000141E786A8
extern const ::google::protobuf::Descriptor* EncryptRequest_descriptor_;   // 0x0000000141E78690

void sub_00000001411EE070(void* p1, void* p2);   // 0x00000001411EE070
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();   // 0x00000001411EE5A0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411EE100
void* sub_00000001411EE100(void* p1, void* p2)
{
    sub_00000001411EE070(p1, p2);
    void* pRegistry;
    void* pInstance0 = Message_141D21098::default_instance_;
    if (!pInstance0)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance0 = Message_141D21098::default_instance_;
    }
    void* pName0 = (void*)ClientSdkVersionInfo_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName0, static_cast<Owned_1406A91E0*>(pInstance0));
    void* pInstance1 = Owner_1411F0400::default_instance_;
    if (!pInstance1)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance1 = Owner_1411F0400::default_instance_;
    }
    void* pName1 = (void*)ConnectRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName1, static_cast<Owned_1406A91E0*>(pInstance1));
    void* pInstance2 = (void*)g_0000000141D21068;
    if (!pInstance2)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance2 = (void*)g_0000000141D21068;
    }
    void* pName2 = (void*)ConnectionMeteringContentHandles_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName2, static_cast<Owned_1406A91E0*>(pInstance2));
    void* pInstance3 = Parent_1411F1B20::default_instance_;
    if (!pInstance3)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance3 = Parent_1411F1B20::default_instance_;
    }
    void* pName3 = (void*)ConnectResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName3, static_cast<Owned_1406A91E0*>(pInstance3));
    void* pInstance4 = (void*)g_0000000141D21080;
    if (!pInstance4)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance4 = (void*)g_0000000141D21080;
    }
    void* pName4 = (void*)BoundService_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName4, static_cast<Owned_1406A91E0*>(pInstance4));
    void* pInstance5 = (void*)g_0000000141D21060;
    if (!pInstance5)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance5 = (void*)g_0000000141D21060;
    }
    void* pName5 = (void*)BindRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName5, static_cast<Owned_1406A91E0*>(pInstance5));
    void* pInstance6 = (void*)g_0000000141D21058;
    if (!pInstance6)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance6 = (void*)g_0000000141D21058;
    }
    void* pName6 = (void*)BindResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName6, static_cast<Owned_1406A91E0*>(pInstance6));
    void* pInstance7 = Defaults_1411F3C60::default_instance_;
    if (!pInstance7)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance7 = Defaults_1411F3C60::default_instance_;
    }
    void* pName7 = (void*)EchoRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName7, static_cast<Owned_1406A91E0*>(pInstance7));
    void* pInstance8 = (void*)g_0000000141D21090;
    if (!pInstance8)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance8 = (void*)g_0000000141D21090;
    }
    void* pName8 = (void*)EchoResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName8, static_cast<Owned_1406A91E0*>(pInstance8));
    void* pInstance9 = (void*)g_0000000141D21070;
    if (!pInstance9)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance9 = (void*)g_0000000141D21070;
    }
    void* pName9 = (void*)DisconnectRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName9, static_cast<Owned_1406A91E0*>(pInstance9));
    void* pInstance10 = (void*)g_0000000141D21050;
    if (!pInstance10)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance10 = (void*)g_0000000141D21050;
    }
    void* pName10 = (void*)DisconnectNotification_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName10, static_cast<Owned_1406A91E0*>(pInstance10));
    void* pInstance11 = (void*)g_0000000141D21088;
    if (!pInstance11)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fconnection_service_2eproto();
        pInstance11 = (void*)g_0000000141D21088;
    }
    void* pName11 = (void*)EncryptRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName11, static_cast<Owned_1406A91E0*>(pInstance11));
}
