// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* Message_default_instance_;   // 0x0000000141E10428
extern Deletable_0000000140714120* g_141E10418;   // 0x0000000141E10418
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* ChannelDescription_default_instance_;   // 0x0000000141E10438
extern Deletable_0000000140714120* ChannelInfo_default_instance_;   // 0x0000000141E10440
extern Deletable_0000000140714120* g_0000000141E10420;   // 0x0000000141E10420
extern Deletable_0000000140714120* MemberAccountInfo_default_instance_;   // 0x0000000141E10410
extern Deletable_0000000140714120* g_141E10430;   // 0x0000000141E10430
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10400;   // 0x0000000141E10400
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10448;   // 0x0000000141E10448
// iblis: differs the same default instance; the other unit names it by its own message type
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Message_descriptor_;   // 0x0000000141F67BD0
extern const ::google::protobuf::Descriptor* ListChannelsOptions_descriptor_;   // 0x0000000141F67C18
extern const ::google::protobuf::Descriptor* ChannelDescription_descriptor_;   // 0x0000000141F67C10
extern const ::google::protobuf::Descriptor* ChannelInfo_descriptor_;   // 0x0000000141F67BB0
extern const ::google::protobuf::Descriptor* ChannelState_descriptor_;   // 0x0000000141F67BF8
extern const ::google::protobuf::Descriptor* MemberAccountInfo_descriptor_;   // 0x0000000141F67BE0
extern const ::google::protobuf::Descriptor* MemberState_descriptor_;   // 0x0000000141F67BC0
extern const ::google::protobuf::Descriptor* Member_descriptor_;   // 0x0000000141F67C20
extern const ::google::protobuf::Descriptor* SubscriberId_descriptor_;   // 0x0000000141F67C38
void sub_141297970(void* pArg1, void* pArg2);   // 0x0000000141297970
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto();   // 0x0000000141297DF0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141297A00
void* sub_0000000141297A00(void* pArg1, void* pArg2)
{
    sub_141297970(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = Message_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = Message_default_instance_; } n = (void*)Message_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10418; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10418; } n = (void*)ListChannelsOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ChannelDescription_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = ChannelDescription_default_instance_; } n = (void*)ChannelDescription_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ChannelInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = ChannelInfo_default_instance_; } n = (void*)ChannelInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10420; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_0000000141E10420; } n = (void*)ChannelState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = MemberAccountInfo_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = MemberAccountInfo_default_instance_; } n = (void*)MemberAccountInfo_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10430; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10430; } n = (void*)MemberState_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10400; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10400; } n = (void*)Member_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10448; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fchannel_types_2eproto(); d = g_141E10448; } n = (void*)SubscriberId_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
