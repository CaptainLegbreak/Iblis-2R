// Registers eleven generated messages' default instances by name, building them on first use.
struct Message { virtual ~Message(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern void* CreateOptions_default_instance_;   // 0x0000000141E102E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10300;   // 0x0000000141E10300
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10320;   // 0x0000000141E10320
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message* default_instance_;   // 0x0000000141E10310
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E102E0;   // 0x0000000141E102E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10330;   // 0x0000000141E10330
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10318;   // 0x0000000141E10318
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E102F8;   // 0x0000000141E102F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10328;   // 0x0000000141E10328
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E102F0;   // 0x0000000141E102F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SessionKey_default_instance_;   // 0x0000000141E10308
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* CreateOptions_descriptor_;   // 0x0000000141F679F8
extern void* StateOptions_descriptor_;   // 0x0000000141F67968
extern void* RestoreOptions_descriptor_;   // 0x0000000141F67988
extern void* SessionId_descriptor_;   // 0x0000000141F67980
extern void* BillingState_descriptor_;   // 0x0000000141F679A8
extern void* SessionConstraint_descriptor_;   // 0x0000000141F679C8
extern void* SessionState_descriptor_;   // 0x0000000141F679D0
extern void* BenefactorId_descriptor_;   // 0x0000000141F679A0
extern void* BenefactorState_descriptor_;   // 0x0000000141F679C0
extern void* SessionVariables_descriptor_;   // 0x0000000141F67A00
extern void* SessionKey_descriptor_;   // 0x0000000141F67960
void sub_14127C1E0(void* pArg1, void* pArg2);   // 0x000000014127C1E0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto();   // 0x000000014127C6E0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014127C270
void* sub_000000014127C270(void* pArg1, void* pArg2)
{
    sub_14127C1E0(pArg1, pArg2);
    Message* d; void* n; void* r;
    d = (Message*)CreateOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)CreateOptions_default_instance_; } n = CreateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E10300; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E10300; } n = StateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E10320; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E10320; } n = RestoreOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = default_instance_; } n = SessionId_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E102E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E102E0; } n = BillingState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E10330; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E10330; } n = SessionConstraint_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E10318; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E10318; } n = SessionState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E102F8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E102F8; } n = BenefactorId_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E10328; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E10328; } n = BenefactorState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)g_0000000141E102F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)g_0000000141E102F0; } n = SessionVariables_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message*)SessionKey_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fsession_types_2eproto(); d = (Message*)SessionKey_default_instance_; } n = SessionKey_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
