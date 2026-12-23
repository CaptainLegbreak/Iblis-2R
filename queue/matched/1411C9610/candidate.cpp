// Registers ten generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_0000000141E0FBB0;   // 0x0000000141E0FBB0
extern Deletable_0000000140714120* g_141E0FBA0;   // 0x0000000141E0FBA0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FBE8;   // 0x0000000141E0FBE8
extern Deletable_0000000140714120* g_0000000141E0FBE0;   // 0x0000000141E0FBE0
extern Deletable_0000000140714120* g_0000000141E0FBB8;   // 0x0000000141E0FBB8
extern Deletable_0000000140714120* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
extern Deletable_0000000140714120* g_141E0FBC8;   // 0x0000000141E0FBC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FBD0;   // 0x0000000141E0FBD0
extern Deletable_0000000140714120* g_0000000141E0FBD8;   // 0x0000000141E0FBD8
extern Deletable_0000000140714120* g_0000000141E0FBA8;   // 0x0000000141E0FBA8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonRequest_descriptor_;   // 0x0000000141F66A20
extern const ::google::protobuf::Descriptor* LogonResult_descriptor_;   // 0x0000000141F66A58
extern const ::google::protobuf::Descriptor* LogonUpdateRequest_descriptor_;   // 0x0000000141F66A38
extern const ::google::protobuf::Descriptor* LogonQueueUpdateRequest_descriptor_;   // 0x0000000141F66A28
extern const ::google::protobuf::Descriptor* ServerStateChangeRequest_descriptor_;   // 0x0000000141F66A10
extern const ::google::protobuf::Descriptor* VersionInfo_descriptor_;   // 0x0000000141F669D0
extern const ::google::protobuf::Descriptor* VersionInfoNotification_descriptor_;   // 0x0000000141F66A00
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsRequest_descriptor_;   // 0x0000000141F669E8
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsResponse_descriptor_;   // 0x0000000141F66A48
extern const ::google::protobuf::Descriptor* VerifyWebCredentialsRequest_descriptor_;   // 0x0000000141F66A18
void sub_1411C9580(void* pArg1, void* pArg2);   // 0x00000001411C9580
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x00000001411C99F0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411C9610
void* sub_00000001411C9610(void* pArg1, void* pArg2)
{
    sub_1411C9580(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_0000000141E0FBB0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBB0; } n = (void*)LogonRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FBA0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_141E0FBA0; } n = (void*)LogonResult_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBE8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBE8; } n = (void*)LogonUpdateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBE0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBE0; } n = (void*)LogonQueueUpdateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBB8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBB8; } n = (void*)ServerStateChangeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = VersionInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = VersionInfo_default_instance_; } n = (void*)VersionInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FBC8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_141E0FBC8; } n = (void*)VersionInfoNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBD0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBD0; } n = (void*)GenerateWebCredentialsRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBD8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBD8; } n = (void*)GenerateWebCredentialsResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBA8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBA8; } n = (void*)VerifyWebCredentialsRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
