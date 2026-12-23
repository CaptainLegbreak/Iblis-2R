// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* SubscribeRequest_default_instance_;   // 0x0000000141E0FF68
extern Deletable_0000000140714120* g_141E0FF48;   // 0x0000000141E0FF48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF58;   // 0x0000000141E0FF58
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF60;   // 0x0000000141E0FF60
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FF80;   // 0x0000000141E0FF80
extern Deletable_0000000140714120* g_141E0FF50;   // 0x0000000141E0FF50
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF88;   // 0x0000000141E0FF88
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FF78;   // 0x0000000141E0FF78
extern Deletable_0000000140714120* g_141E0FF70;   // 0x0000000141E0FF70
// iblis: differs the same default instance; the other unit names it by its own message type
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F671E8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67168
extern const ::google::protobuf::Descriptor* UpdateRequest_descriptor_;   // 0x0000000141F671B8
extern const ::google::protobuf::Descriptor* QueryRequest_descriptor_;   // 0x0000000141F671A0
extern const ::google::protobuf::Descriptor* QueryResponse_descriptor_;   // 0x0000000141F671D8
extern const ::google::protobuf::Descriptor* BatchSubscribeRequest_descriptor_;   // 0x0000000141F67178
extern const ::google::protobuf::Descriptor* SubscribeResult_descriptor_;   // 0x0000000141F67188
extern const ::google::protobuf::Descriptor* BatchSubscribeResponse_descriptor_;   // 0x0000000141F67180
extern const ::google::protobuf::Descriptor* BatchUnsubscribeRequest_descriptor_;   // 0x0000000141F671C0
void sub_14121CF70(void* pArg1, void* pArg2);   // 0x000000014121CF70
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x000000014121D380
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014121D000
void* sub_000000014121D000(void* pArg1, void* pArg2)
{
    sub_14121CF70(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = SubscribeRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = SubscribeRequest_default_instance_; } n = (void*)SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF48; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF48; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF58; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF58; } n = (void*)UpdateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF60; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF60; } n = (void*)QueryRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FF80; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_0000000141E0FF80; } n = (void*)QueryResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF50; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF50; } n = (void*)BatchSubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF88; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF88; } n = (void*)SubscribeResult_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FF78; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_0000000141E0FF78; } n = (void*)BatchSubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF70; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141E0FF70; } n = (void*)BatchUnsubscribeRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
