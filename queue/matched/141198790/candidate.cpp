// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* SubscribeRequest_default_instance_;   // 0x0000000141D20D38
extern Deletable_00000001406A4420* g_141D20D40;   // 0x0000000141D20D40
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20D48;   // 0x0000000141D20D48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20D58;   // 0x0000000141D20D58
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20D30;   // 0x0000000141D20D30
extern Deletable_00000001406A4420* g_141D20D50;   // 0x0000000141D20D50
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20D28;   // 0x0000000141D20D28
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20D20;   // 0x0000000141D20D20
extern Deletable_00000001406A4420* g_141D20D60;   // 0x0000000141D20D60
// iblis: differs the same default instance; the other unit names it by its own message type
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E77F78
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E77EF8
extern const ::google::protobuf::Descriptor* UpdateRequest_descriptor_;   // 0x0000000141E77F48
extern const ::google::protobuf::Descriptor* QueryRequest_descriptor_;   // 0x0000000141E77F30
extern const ::google::protobuf::Descriptor* QueryResponse_descriptor_;   // 0x0000000141E77F68
extern const ::google::protobuf::Descriptor* BatchSubscribeRequest_descriptor_;   // 0x0000000141E77F08
extern const ::google::protobuf::Descriptor* SubscribeResult_descriptor_;   // 0x0000000141E77F18
extern const ::google::protobuf::Descriptor* BatchSubscribeResponse_descriptor_;   // 0x0000000141E77F10
extern const ::google::protobuf::Descriptor* BatchUnsubscribeRequest_descriptor_;   // 0x0000000141E77F50
void sub_141198700(void* pArg1, void* pArg2);   // 0x0000000141198700
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x0000000141198B10
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141198790
void* sub_0000000141198790(void* pArg1, void* pArg2)
{
    sub_141198700(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = SubscribeRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = SubscribeRequest_default_instance_; } n = (void*)SubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D40; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D40; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D48; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D48; } n = (void*)UpdateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D58; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D58; } n = (void*)QueryRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20D30; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_0000000141D20D30; } n = (void*)QueryResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D50; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D50; } n = (void*)BatchSubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D28; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D28; } n = (void*)SubscribeResult_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20D20; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_0000000141D20D20; } n = (void*)BatchSubscribeResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20D60; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto(); d = g_141D20D60; } n = (void*)BatchUnsubscribeRequest_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
