// Registers six generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern void* g_0000000141E10470;   // 0x0000000141E10470
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10460;   // 0x0000000141E10460
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10468;   // 0x0000000141E10468
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10450;   // 0x0000000141E10450
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10458;   // 0x0000000141E10458
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10478;   // 0x0000000141E10478
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SessionOptions_descriptor_;   // 0x0000000141F67C50
extern void* SessionState_descriptor_;   // 0x0000000141F67CB0
extern void* SessionIdentifier_descriptor_;   // 0x0000000141F67C90
extern void* GameSessionInfo_descriptor_;   // 0x0000000141F67C70
extern void* GameSessionLocation_descriptor_;   // 0x0000000141F67C68
extern void* IgrId_descriptor_;   // 0x0000000141F67CA0
void sub_1412A0140(void* pArg1, void* pArg2);   // 0x00000001412A0140
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto();   // 0x00000001412A0470
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412A01D0
void* sub_00000001412A01D0(void* pArg1, void* pArg2)
{
    sub_1412A0140(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = (Deletable_0000000140714120*)g_0000000141E10470; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10470; } n = SessionOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Deletable_0000000140714120*)g_0000000141E10460; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10460; } n = SessionState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Deletable_0000000140714120*)g_0000000141E10468; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10468; } n = SessionIdentifier_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Deletable_0000000140714120*)g_0000000141E10450; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10450; } n = GameSessionInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Deletable_0000000140714120*)g_0000000141E10458; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10458; } n = GameSessionLocation_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Deletable_0000000140714120*)g_0000000141E10478; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsession_types_2eproto(); d = (Deletable_0000000140714120*)g_0000000141E10478; } n = IgrId_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
