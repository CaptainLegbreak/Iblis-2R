// Registers six generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* g_0000000141D21250;   // 0x0000000141D21250
extern Deletable_00000001406A4420* g_141D21248;   // 0x0000000141D21248
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D21240;   // 0x0000000141D21240
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D21230;   // 0x0000000141D21230
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D21238;   // 0x0000000141D21238
extern Deletable_00000001406A4420* g_0000000141D21228;   // 0x0000000141D21228
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SessionOptions_descriptor_;   // 0x0000000141E789E0
extern const ::google::protobuf::Descriptor* SessionState_descriptor_;   // 0x0000000141E78A40
extern const ::google::protobuf::Descriptor* SessionIdentifier_descriptor_;   // 0x0000000141E78A20
extern const ::google::protobuf::Descriptor* GameSessionInfo_descriptor_;   // 0x0000000141E78A00
extern const ::google::protobuf::Descriptor* GameSessionLocation_descriptor_;   // 0x0000000141E789F8
extern const ::google::protobuf::Descriptor* IgrId_descriptor_;   // 0x0000000141E78A30
void sub_14121B5F0(void* pArg1, void* pArg2);   // 0x000000014121B5F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();   // 0x000000014121B920
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014121B680
void* sub_000000014121B680(void* pArg1, void* pArg2)
{
    sub_14121B5F0(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = g_0000000141D21250; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_0000000141D21250; } n = (void*)SessionOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21248; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_141D21248; } n = (void*)SessionState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21240; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_141D21240; } n = (void*)SessionIdentifier_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21230; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_141D21230; } n = (void*)GameSessionInfo_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21238; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_0000000141D21238; } n = (void*)GameSessionLocation_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21228; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = g_0000000141D21228; } n = (void*)IgrId_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
