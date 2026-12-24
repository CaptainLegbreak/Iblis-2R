// Registers ten generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* g_0000000141D20998;   // 0x0000000141D20998
extern Deletable_00000001406A4420* g_141D20978;   // 0x0000000141D20978
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20988;   // 0x0000000141D20988
extern Deletable_00000001406A4420* g_0000000141D20980;   // 0x0000000141D20980
extern Deletable_00000001406A4420* g_0000000141D209A0;   // 0x0000000141D209A0
extern Deletable_00000001406A4420* VersionInfo_default_instance_;   // 0x0000000141D209A8
extern Deletable_00000001406A4420* g_141D209B0;   // 0x0000000141D209B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D209C0;   // 0x0000000141D209C0
extern Deletable_00000001406A4420* g_0000000141D209B8;   // 0x0000000141D209B8
extern Deletable_00000001406A4420* g_0000000141D20990;   // 0x0000000141D20990
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LogonRequest_descriptor_;   // 0x0000000141E777B0
extern const ::google::protobuf::Descriptor* LogonResult_descriptor_;   // 0x0000000141E777E8
extern const ::google::protobuf::Descriptor* LogonUpdateRequest_descriptor_;   // 0x0000000141E777C8
extern const ::google::protobuf::Descriptor* LogonQueueUpdateRequest_descriptor_;   // 0x0000000141E777B8
extern const ::google::protobuf::Descriptor* ServerStateChangeRequest_descriptor_;   // 0x0000000141E777A0
extern const ::google::protobuf::Descriptor* VersionInfo_descriptor_;   // 0x0000000141E77760
extern const ::google::protobuf::Descriptor* VersionInfoNotification_descriptor_;   // 0x0000000141E77790
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsRequest_descriptor_;   // 0x0000000141E77778
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsResponse_descriptor_;   // 0x0000000141E777D8
extern const ::google::protobuf::Descriptor* VerifyWebCredentialsRequest_descriptor_;   // 0x0000000141E777A8
void sub_141144E20(void* pArg1, void* pArg2);   // 0x0000000141144E20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x0000000141145290
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141144EB0
void* sub_0000000141144EB0(void* pArg1, void* pArg2)
{
    sub_141144E20(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = g_0000000141D20998; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D20998; } n = (void*)LogonRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20978; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_141D20978; } n = (void*)LogonResult_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20988; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D20988; } n = (void*)LogonUpdateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20980; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D20980; } n = (void*)LogonQueueUpdateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D209A0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D209A0; } n = (void*)ServerStateChangeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = VersionInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = VersionInfo_default_instance_; } n = (void*)VersionInfo_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D209B0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_141D209B0; } n = (void*)VersionInfoNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D209C0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D209C0; } n = (void*)GenerateWebCredentialsRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D209B8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D209B8; } n = (void*)GenerateWebCredentialsResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20990; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto(); d = g_0000000141D20990; } n = (void*)VerifyWebCredentialsRequest_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
