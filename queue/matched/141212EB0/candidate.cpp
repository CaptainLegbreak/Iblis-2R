// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* Message_default_instance_;   // 0x0000000141D21210
extern Deletable_00000001406A4420* g_141D21220;   // 0x0000000141D21220
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* ChannelDescription_default_instance_;   // 0x0000000141D211F0
extern Deletable_00000001406A4420* ChannelInfo_default_instance_;   // 0x0000000141D211F8
extern Deletable_00000001406A4420* g_0000000141D21208;   // 0x0000000141D21208
extern Deletable_00000001406A4420* MemberAccountInfo_default_instance_;   // 0x0000000141D211E0
extern Deletable_00000001406A4420* g_141D21218;   // 0x0000000141D21218
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D211D8;   // 0x0000000141D211D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D21200;   // 0x0000000141D21200
// iblis: differs the same default instance; the other unit names it by its own message type
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Message_descriptor_;   // 0x0000000141E78960
extern const ::google::protobuf::Descriptor* ListChannelsOptions_descriptor_;   // 0x0000000141E789A8
extern const ::google::protobuf::Descriptor* ChannelDescription_descriptor_;   // 0x0000000141E789A0
extern const ::google::protobuf::Descriptor* ChannelInfo_descriptor_;   // 0x0000000141E78940
extern const ::google::protobuf::Descriptor* ChannelState_descriptor_;   // 0x0000000141E78988
extern const ::google::protobuf::Descriptor* MemberAccountInfo_descriptor_;   // 0x0000000141E78970
extern const ::google::protobuf::Descriptor* MemberState_descriptor_;   // 0x0000000141E78950
extern const ::google::protobuf::Descriptor* Member_descriptor_;   // 0x0000000141E789B0
extern const ::google::protobuf::Descriptor* SubscriberId_descriptor_;   // 0x0000000141E789C8
void sub_141212E20(void* pArg1, void* pArg2);   // 0x0000000141212E20
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x00000001412132A0
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141212EB0
void* sub_0000000141212EB0(void* pArg1, void* pArg2)
{
    sub_141212E20(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = Message_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = Message_default_instance_; } n = (void*)Message_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21220; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141D21220; } n = (void*)ListChannelsOptions_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ChannelDescription_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = ChannelDescription_default_instance_; } n = (void*)ChannelDescription_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ChannelInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = ChannelInfo_default_instance_; } n = (void*)ChannelInfo_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D21208; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_0000000141D21208; } n = (void*)ChannelState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = MemberAccountInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = MemberAccountInfo_default_instance_; } n = (void*)MemberAccountInfo_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21218; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141D21218; } n = (void*)MemberState_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D211D8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141D211D8; } n = (void*)Member_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D21200; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141D21200; } n = (void*)SubscriberId_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
