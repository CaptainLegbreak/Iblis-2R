// Registers six generated messages' default instances by name, building them on first use.
struct Deletable_0000000141234D00 { virtual ~Deletable_0000000141234D00(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_0000000141234D00* CreateChannelServerOptions_default_instance_;   // 0x0000000141D212F8
extern Deletable_0000000141234D00* g_0000000141D212F0;   // 0x0000000141D212F0
extern Deletable_0000000141234D00* ChannelStateAssignment_default_instance_;   // 0x0000000141D21300
extern Deletable_0000000141234D00* UpdateMemberStateOptions_default_instance_;   // 0x0000000141D21310
extern Deletable_0000000141234D00* MemberStateAssignment_default_instance_;   // 0x0000000141D21308
extern Deletable_0000000141234D00* ActiveChannelDescription_default_instance_;   // 0x0000000141D212E8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CreateChannelServerOptions_descriptor_;   // 0x0000000141E78C20
extern const ::google::protobuf::Descriptor* ChannelStateOptions_descriptor_;   // 0x0000000141E78C08
extern const ::google::protobuf::Descriptor* ChannelStateAssignment_descriptor_;   // 0x0000000141E78BC0
extern const ::google::protobuf::Descriptor* UpdateMemberStateOptions_descriptor_;   // 0x0000000141E78BE0
extern const ::google::protobuf::Descriptor* MemberStateAssignment_descriptor_;   // 0x0000000141E78BF8
extern const ::google::protobuf::Descriptor* ActiveChannelDescription_descriptor_;   // 0x0000000141E78C10
void sub_141234B20(void* pArg1, void* pArg2);   // 0x0000000141234B20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();   // 0x0000000141234E20
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141234BB0
void* sub_0000000141234BB0(void* pArg1, void* pArg2)
{
    sub_141234B20(pArg1, pArg2);
    Deletable_0000000141234D00* d; void* n; void* r;
    d = CreateChannelServerOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = CreateChannelServerOptions_default_instance_; } n = (void*)CreateChannelServerOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D212F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = g_0000000141D212F0; } n = (void*)ChannelStateOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ChannelStateAssignment_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = ChannelStateAssignment_default_instance_; } n = (void*)ChannelStateAssignment_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = UpdateMemberStateOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = UpdateMemberStateOptions_default_instance_; } n = (void*)UpdateMemberStateOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = MemberStateAssignment_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = MemberStateAssignment_default_instance_; } n = (void*)MemberStateAssignment_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ActiveChannelDescription_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = ActiveChannelDescription_default_instance_; } n = (void*)ActiveChannelDescription_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
