// Registers eleven generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* CreateOptions_default_instance_;   // 0x0000000141E102E8
extern Deletable_0000000140714120* g_0000000141E10300;   // 0x0000000141E10300
extern Deletable_0000000140714120* g_0000000141E10320;   // 0x0000000141E10320
extern Deletable_0000000140714120* g_141E10310;   // 0x0000000141E10310
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E102E0;   // 0x0000000141E102E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10330;   // 0x0000000141E10330
extern Deletable_0000000140714120* g_141E10318;   // 0x0000000141E10318
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E102F8;   // 0x0000000141E102F8
extern Deletable_0000000140714120* g_141E10328;   // 0x0000000141E10328
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E102F0;   // 0x0000000141E102F0
extern Deletable_0000000140714120* SessionKey_default_instance_;   // 0x0000000141E10308
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateOptions_descriptor_;   // 0x0000000141F679F8
extern const ::google::protobuf::Descriptor* StateOptions_descriptor_;   // 0x0000000141F67968
extern const ::google::protobuf::Descriptor* RestoreOptions_descriptor_;   // 0x0000000141F67988
extern const ::google::protobuf::Descriptor* SessionId_descriptor_;   // 0x0000000141F67980
extern const ::google::protobuf::Descriptor* BillingState_descriptor_;   // 0x0000000141F679A8
extern const ::google::protobuf::Descriptor* SessionConstraint_descriptor_;   // 0x0000000141F679C8
extern const ::google::protobuf::Descriptor* SessionState_descriptor_;   // 0x0000000141F679D0
extern const ::google::protobuf::Descriptor* BenefactorId_descriptor_;   // 0x0000000141F679A0
extern const ::google::protobuf::Descriptor* BenefactorState_descriptor_;   // 0x0000000141F679C0
extern const ::google::protobuf::Descriptor* SessionVariables_descriptor_;   // 0x0000000141F67A00
extern const ::google::protobuf::Descriptor* SessionKey_descriptor_;   // 0x0000000141F67960
void sub_14127C1E0(void* pArg1, void* pArg2);   // 0x000000014127C1E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x000000014127C6E0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014127C270
void* sub_000000014127C270(void* pArg1, void* pArg2)
{
    sub_14127C1E0(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = CreateOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = CreateOptions_default_instance_; } n = (void*)CreateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10300; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141E10300; } n = (void*)StateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10320; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141E10320; } n = (void*)RestoreOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10310; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141E10310; } n = (void*)SessionId_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E102E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141E102E0; } n = (void*)BillingState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10330; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141E10330; } n = (void*)SessionConstraint_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10318; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141E10318; } n = (void*)SessionState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E102F8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141E102F8; } n = (void*)BenefactorId_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10328; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_141E10328; } n = (void*)BenefactorState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E102F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = g_0000000141E102F0; } n = (void*)SessionVariables_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SessionKey_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = SessionKey_default_instance_; } n = (void*)SessionKey_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
