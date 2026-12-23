// Registers six generated messages' default instances by name, building them on first use.
struct Deletable_00000001412B9850 { virtual ~Deletable_00000001412B9850(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_00000001412B9850* CreateChannelServerOptions_default_instance_;   // 0x0000000141E10518
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B9850* g_0000000141E10520;   // 0x0000000141E10520
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B9850* ChannelStateAssignment_default_instance_;   // 0x0000000141E10510
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B9850* UpdateMemberStateOptions_default_instance_;   // 0x0000000141E10530
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B9850* MemberStateAssignment_default_instance_;   // 0x0000000141E10538
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412B9850* ActiveChannelDescription_default_instance_;   // 0x0000000141E10528
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* CreateChannelServerOptions_descriptor_;   // 0x0000000141F67E90
extern void* ChannelStateOptions_descriptor_;   // 0x0000000141F67E78
extern void* ChannelStateAssignment_descriptor_;   // 0x0000000141F67E30
extern void* UpdateMemberStateOptions_descriptor_;   // 0x0000000141F67E50
extern void* MemberStateAssignment_descriptor_;   // 0x0000000141F67E68
extern void* ActiveChannelDescription_descriptor_;   // 0x0000000141F67E80
void sub_1412B9670(void* pArg1, void* pArg2);   // 0x00000001412B9670
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();   // 0x00000001412B9970
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412B9700
void* sub_00000001412B9700(void* pArg1, void* pArg2)
{
    sub_1412B9670(pArg1, pArg2);
    Deletable_00000001412B9850* d; void* n; void* r;
    d = CreateChannelServerOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = CreateChannelServerOptions_default_instance_; } n = CreateChannelServerOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10520; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = g_0000000141E10520; } n = ChannelStateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ChannelStateAssignment_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = ChannelStateAssignment_default_instance_; } n = ChannelStateAssignment_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = UpdateMemberStateOptions_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = UpdateMemberStateOptions_default_instance_; } n = UpdateMemberStateOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = MemberStateAssignment_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = MemberStateAssignment_default_instance_; } n = MemberStateAssignment_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ActiveChannelDescription_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto(); d = ActiveChannelDescription_default_instance_; } n = ActiveChannelDescription_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
