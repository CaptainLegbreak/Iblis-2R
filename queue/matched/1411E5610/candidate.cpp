// Registers eight generated messages' default instances by name, building them on first use.
struct Deletable_00000001411E57C0 { virtual ~Deletable_00000001411E57C0(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001411E57C0* g_0000000141D21028;   // 0x0000000141D21028
extern Deletable_00000001411E57C0* Address_default_instance_;   // 0x0000000141D21040
extern Deletable_00000001411E57C0* g_0000000141D21030;   // 0x0000000141D21030
extern Deletable_00000001411E57C0* ObjectAddress_default_instance_;   // 0x0000000141D21008
extern Deletable_00000001411E57C0* g_0000000141D21020;   // 0x0000000141D21020
extern Deletable_00000001411E57C0* ErrorInfo_default_instance_;   // 0x0000000141D21018
extern Deletable_00000001411E57C0* g_0000000141D21038;   // 0x0000000141D21038
extern Deletable_00000001411E57C0* g_0000000141D21010;   // 0x0000000141D21010
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* NO_RESPONSE_descriptor_;   // 0x0000000141E78570
extern const ::google::protobuf::Descriptor* Address_descriptor_;   // 0x0000000141E785A8
extern const ::google::protobuf::Descriptor* ProcessId_descriptor_;   // 0x0000000141E78578
extern const ::google::protobuf::Descriptor* ObjectAddress_descriptor_;   // 0x0000000141E78598
extern const ::google::protobuf::Descriptor* NoData_descriptor_;   // 0x0000000141E78590
extern const ::google::protobuf::Descriptor* ErrorInfo_descriptor_;   // 0x0000000141E785A0
extern const ::google::protobuf::Descriptor* FanoutTarget_descriptor_;   // 0x0000000141E785D0
extern const ::google::protobuf::Descriptor* Header_descriptor_;   // 0x0000000141E78560
void sub_1411E5580(void* pArg1, void* pArg2);   // 0x00000001411E5580
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto();   // 0x00000001411E5930
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411E5610
void* sub_00000001411E5610(void* pArg1, void* pArg2)
{
    sub_1411E5580(pArg1, pArg2);
    Deletable_00000001411E57C0* d; void* n; void* r;
    d = g_0000000141D21028; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141D21028; } n = (void*)NO_RESPONSE_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = Address_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = Address_default_instance_; } n = (void*)Address_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21030; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141D21030; } n = (void*)ProcessId_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ObjectAddress_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = ObjectAddress_default_instance_; } n = (void*)ObjectAddress_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21020; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141D21020; } n = (void*)NoData_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ErrorInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = ErrorInfo_default_instance_; } n = (void*)ErrorInfo_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21038; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141D21038; } n = (void*)FanoutTarget_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21010; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frpc_types_2eproto(); d = g_0000000141D21010; } n = (void*)Header_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
