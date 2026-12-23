// Registers eight generated messages' default instances by name, building them on first use.
struct Deletable_000000014126A160 { virtual ~Deletable_000000014126A160(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_000000014126A160* g_0000000141E10240;   // 0x0000000141E10240
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* Address_default_instance_;   // 0x0000000141E10250
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* g_0000000141E10248;   // 0x0000000141E10248
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* ObjectAddress_default_instance_;   // 0x0000000141E10268
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* g_0000000141E10230;   // 0x0000000141E10230
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* ErrorInfo_default_instance_;   // 0x0000000141E10238
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* g_0000000141E10258;   // 0x0000000141E10258
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014126A160* g_0000000141E10260;   // 0x0000000141E10260
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* NO_RESPONSE_descriptor_;   // 0x0000000141F677E0
extern void* Address_descriptor_;   // 0x0000000141F67818
extern void* ProcessId_descriptor_;   // 0x0000000141F677E8
extern void* ObjectAddress_descriptor_;   // 0x0000000141F67808
extern void* NoData_descriptor_;   // 0x0000000141F67800
extern void* ErrorInfo_descriptor_;   // 0x0000000141F67810
extern void* FanoutTarget_descriptor_;   // 0x0000000141F67840
extern void* Header_descriptor_;   // 0x0000000141F677D0
void sub_141269F20(void* pArg1, void* pArg2);   // 0x0000000141269F20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x000000014126A2D0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141269FB0
void* sub_0000000141269FB0(void* pArg1, void* pArg2)
{
    sub_141269F20(pArg1, pArg2);
    Deletable_000000014126A160* d; void* n; void* r;
    d = g_0000000141E10240; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141E10240; } n = NO_RESPONSE_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = Address_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = Address_default_instance_; } n = Address_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10248; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141E10248; } n = ProcessId_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ObjectAddress_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = ObjectAddress_default_instance_; } n = ObjectAddress_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10230; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141E10230; } n = NoData_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ErrorInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = ErrorInfo_default_instance_; } n = ErrorInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10258; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141E10258; } n = FanoutTarget_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10260; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141E10260; } n = Header_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
