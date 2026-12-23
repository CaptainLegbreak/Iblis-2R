// Registers nine generated messages' default instances by name, building them on first use.
struct Message_14129DDF0 { virtual ~Message_14129DDF0(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern void* Message_default_instance_;   // 0x0000000141E10428
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_14129DDF0* g_141E10418;   // 0x0000000141E10418
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_14129DDF0* ChannelDescription_default_instance_;   // 0x0000000141E10438
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ChannelInfo_default_instance_;   // 0x0000000141E10440
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10420;   // 0x0000000141E10420
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* MemberAccountInfo_default_instance_;   // 0x0000000141E10410
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_14129DDF0* g_141E10430;   // 0x0000000141E10430
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_14129DDF0* g_0000000141E10400;   // 0x0000000141E10400
// iblis: differs the same default instance; the other unit names it by its own message type
extern Message_14129DDF0* SubscriberId_default_instance_;   // 0x0000000141E10448
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Message_descriptor_;   // 0x0000000141F67BD0
extern void* ListChannelsOptions_descriptor_;   // 0x0000000141F67C18
extern void* ChannelDescription_descriptor_;   // 0x0000000141F67C10
extern void* ChannelInfo_descriptor_;   // 0x0000000141F67BB0
extern void* ChannelState_descriptor_;   // 0x0000000141F67BF8
extern void* MemberAccountInfo_descriptor_;   // 0x0000000141F67BE0
extern void* MemberState_descriptor_;   // 0x0000000141F67BC0
extern void* Member_descriptor_;   // 0x0000000141F67C20
extern void* SubscriberId_descriptor_;   // 0x0000000141F67C38
void sub_141297970(void* pArg1, void* pArg2);   // 0x0000000141297970
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x0000000141297DF0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141297A00
void* sub_0000000141297A00(void* pArg1, void* pArg2)
{
    sub_141297970(pArg1, pArg2);
    Message_14129DDF0* d; void* n; void* r;
    d = (Message_14129DDF0*)Message_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = (Message_14129DDF0*)Message_default_instance_; } n = Message_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10418; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10418; } n = ListChannelsOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ChannelDescription_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = ChannelDescription_default_instance_; } n = ChannelDescription_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_14129DDF0*)ChannelInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = (Message_14129DDF0*)ChannelInfo_default_instance_; } n = ChannelInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_14129DDF0*)g_0000000141E10420; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = (Message_14129DDF0*)g_0000000141E10420; } n = ChannelState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (Message_14129DDF0*)MemberAccountInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = (Message_14129DDF0*)MemberAccountInfo_default_instance_; } n = MemberAccountInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10430; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10430; } n = MemberState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10400; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_0000000141E10400; } n = Member_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SubscriberId_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = SubscriberId_default_instance_; } n = SubscriberId_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
