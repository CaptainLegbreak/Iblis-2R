// Registers eleven generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* CreateOptions_default_instance_;   // 0x0000000141D210C0
extern Deletable_00000001406A4420* g_0000000141D210D8;   // 0x0000000141D210D8
extern Deletable_00000001406A4420* g_0000000141D21100;   // 0x0000000141D21100
extern Deletable_00000001406A4420* g_141D210F8;   // 0x0000000141D210F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D210B8;   // 0x0000000141D210B8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D210E8;   // 0x0000000141D210E8
extern Deletable_00000001406A4420* g_141D21108;   // 0x0000000141D21108
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D210D0;   // 0x0000000141D210D0
extern Deletable_00000001406A4420* g_141D210E0;   // 0x0000000141D210E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D210C8;   // 0x0000000141D210C8
extern Deletable_00000001406A4420* SessionKey_default_instance_;   // 0x0000000141D210F0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateOptions_descriptor_;   // 0x0000000141E78788
extern const ::google::protobuf::Descriptor* StateOptions_descriptor_;   // 0x0000000141E786F8
extern const ::google::protobuf::Descriptor* RestoreOptions_descriptor_;   // 0x0000000141E78718
extern const ::google::protobuf::Descriptor* SessionId_descriptor_;   // 0x0000000141E78710
extern const ::google::protobuf::Descriptor* BillingState_descriptor_;   // 0x0000000141E78738
extern const ::google::protobuf::Descriptor* SessionConstraint_descriptor_;   // 0x0000000141E78758
extern const ::google::protobuf::Descriptor* SessionState_descriptor_;   // 0x0000000141E78760
extern const ::google::protobuf::Descriptor* BenefactorId_descriptor_;   // 0x0000000141E78730
extern const ::google::protobuf::Descriptor* BenefactorState_descriptor_;   // 0x0000000141E78750
extern const ::google::protobuf::Descriptor* SessionVariables_descriptor_;   // 0x0000000141E78790
extern const ::google::protobuf::Descriptor* SessionKey_descriptor_;   // 0x0000000141E786F0
void sub_1411F76E0(void* pArg1, void* pArg2);   // 0x00000001411F76E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x00000001411F7BE0
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411F7770
void* sub_00000001411F7770(void* pArg1, void* pArg2)
{
    sub_1411F76E0(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = CreateOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = CreateOptions_default_instance_; } n = (void*)CreateOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D210D8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141D210D8; } n = (void*)StateOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21100; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141D21100; } n = (void*)RestoreOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D210F8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141D210F8; } n = (void*)SessionId_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D210B8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141D210B8; } n = (void*)BillingState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D210E8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141D210E8; } n = (void*)SessionConstraint_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21108; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141D21108; } n = (void*)SessionState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D210D0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141D210D0; } n = (void*)BenefactorId_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D210E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141D210E0; } n = (void*)BenefactorState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D210C8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141D210C8; } n = (void*)SessionVariables_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = SessionKey_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = SessionKey_default_instance_; } n = (void*)SessionKey_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
