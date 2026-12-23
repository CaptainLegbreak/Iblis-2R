// Registers nine generated messages' default instances by name, building them on first use.
struct D2Object140C60CC0Strc { virtual ~D2Object140C60CC0Strc(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E0FDE0;   // 0x0000000141E0FDE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern D2Object140C60CC0Strc* SubscribeResponse_default_instance_;   // 0x0000000141E0FDB8
extern Deletable_0000000140714120* g_0000000141E0FDE8;   // 0x0000000141E0FDE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern D2Object140C60CC0Strc* g_0000000141E0FDF0;   // 0x0000000141E0FDF0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FDF8;   // 0x0000000141E0FDF8
// iblis: differs the same default instance; the other unit names it by its own message type
struct Request_14110F080;
extern Request_14110F080* ChannelAddedNotification_default_instance_;   // 0x0000000141E0FDD0
struct Message_1411FC360;
extern Message_1411FC360* g_0000000141E0FDC0;   // 0x0000000141E0FDC0
// iblis: differs the same default instance; the other unit names it by its own message type
struct Message1411FD5E0;
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141E0FDC8
struct Message;
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141E0FDD8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F66E80
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141F66E38
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F66E20
extern const ::google::protobuf::Descriptor* GetStateRequest_descriptor_;   // 0x0000000141F66E58
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141F66E98
extern const ::google::protobuf::Descriptor* ChannelAddedNotification_descriptor_;   // 0x0000000141F66E18
extern const ::google::protobuf::Descriptor* ChannelRemovedNotification_descriptor_;   // 0x0000000141F66E48
extern const ::google::protobuf::Descriptor* ReceivedInvitationAddedNotification_descriptor_;   // 0x0000000141F66E28
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141F66E88
void sub_1411F94C0(void* pArg1, void* pArg2);   // 0x00000001411F94C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto();   // 0x00000001411F98D0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411F9550
void* sub_00000001411F9550(void* pArg1, void* pArg2)
{
    sub_1411F94C0(pArg1, pArg2);
    D2Object140C60CC0Strc* d; void* n; void* r;
    d = (D2Object140C60CC0Strc*)g_0000000141E0FDE0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)g_0000000141E0FDE0; } n = (void*)SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = SubscribeResponse_default_instance_; } n = (void*)SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)g_0000000141E0FDE8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)g_0000000141E0FDE8; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)((Deletable_0000000140714120*)g_0000000141E0FDF0); if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)((Deletable_0000000140714120*)g_0000000141E0FDF0); } n = (void*)GetStateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)g_0000000141E0FDF8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)g_0000000141E0FDF8; } n = (void*)GetStateResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)ChannelAddedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)ChannelAddedNotification_default_instance_; } n = (void*)ChannelAddedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)g_0000000141E0FDC0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)g_0000000141E0FDC0; } n = (void*)ChannelRemovedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)ReceivedInvitationAddedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)ReceivedInvitationAddedNotification_default_instance_; } n = (void*)ReceivedInvitationAddedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (D2Object140C60CC0Strc*)ReceivedInvitationRemovedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140C60CC0Strc*)ReceivedInvitationRemovedNotification_default_instance_; } n = (void*)ReceivedInvitationRemovedNotification_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
