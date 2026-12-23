// Registers ten generated messages' default instances by name, building them on first use.
struct Message_1411CCED0 { virtual ~Message_1411CCED0(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern void* g_0000000141E0FBB0;   // 0x0000000141E0FBB0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_1411CCED0* g_0000000141E0FBA0;   // 0x0000000141E0FBA0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBE8;   // 0x0000000141E0FBE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBE0;   // 0x0000000141E0FBE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBB8;   // 0x0000000141E0FBB8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_1411CCED0* g_141E0FBC8;   // 0x0000000141E0FBC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBD0;   // 0x0000000141E0FBD0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBD8;   // 0x0000000141E0FBD8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E0FBA8;   // 0x0000000141E0FBA8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogonRequest_descriptor_;   // 0x0000000141F66A20
extern void* LogonResult_descriptor_;   // 0x0000000141F66A58
extern void* LogonUpdateRequest_descriptor_;   // 0x0000000141F66A38
extern void* LogonQueueUpdateRequest_descriptor_;   // 0x0000000141F66A28
extern void* ServerStateChangeRequest_descriptor_;   // 0x0000000141F66A10
extern void* VersionInfo_descriptor_;   // 0x0000000141F669D0
extern void* VersionInfoNotification_descriptor_;   // 0x0000000141F66A00
extern void* GenerateWebCredentialsRequest_descriptor_;   // 0x0000000141F669E8
extern void* GenerateWebCredentialsResponse_descriptor_;   // 0x0000000141F66A48
extern void* VerifyWebCredentialsRequest_descriptor_;   // 0x0000000141F66A18
void sub_1411C9580(void* pArg1, void* pArg2);   // 0x00000001411C9580
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x00000001411C99F0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411C9610
void* sub_00000001411C9610(void* pArg1, void* pArg2)
{
    sub_1411C9580(pArg1, pArg2);
    Message_1411CCED0* d; void* n; void* r;
    d = (Message_1411CCED0*)g_0000000141E0FBB0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBB0; } n = LogonRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FBA0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141E0FBA0; } n = LogonResult_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBE8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBE8; } n = LogonUpdateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBE0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBE0; } n = LogonQueueUpdateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBB8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBB8; } n = ServerStateChangeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)VersionInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)VersionInfo_default_instance_; } n = VersionInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FBC8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_141E0FBC8; } n = VersionInfoNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBD0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBD0; } n = GenerateWebCredentialsRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBD8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBD8; } n = GenerateWebCredentialsResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_1411CCED0*)g_0000000141E0FBA8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = (Message_1411CCED0*)g_0000000141E0FBA8; } n = VerifyWebCredentialsRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
