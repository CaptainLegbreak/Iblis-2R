// Registers nine generated messages' default instances by name, building them on first use.
struct D2Object140BE58B0Strc { virtual ~D2Object140BE58B0Strc(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* g_0000000141D20BC8;   // 0x0000000141D20BC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern D2Object140BE58B0Strc* SubscribeResponse_default_instance_;   // 0x0000000141D20BA8
extern Deletable_00000001406A4420* g_0000000141D20BD0;   // 0x0000000141D20BD0
// iblis: differs the same default instance; the other unit names it by its own message type
extern D2Object140BE58B0Strc* g_0000000141D20BC0;   // 0x0000000141D20BC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20BB0;   // 0x0000000141D20BB0
// iblis: differs the same default instance; the other unit names it by its own message type
struct Request_14108ACA0;
extern Request_14108ACA0* ChannelAddedNotification_default_instance_;   // 0x0000000141D20BA0
struct Message_141177B20;
extern Message_141177B20* g_0000000141D20B98;   // 0x0000000141D20B98
// iblis: differs the same default instance; the other unit names it by its own message type
struct Message1411FD5E0;
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141D20B90
struct Message;
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141D20BB8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E77C10
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141E77BC8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E77BB0
extern const ::google::protobuf::Descriptor* GetStateRequest_descriptor_;   // 0x0000000141E77BE8
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141E77C28
extern const ::google::protobuf::Descriptor* ChannelAddedNotification_descriptor_;   // 0x0000000141E77BA8
extern const ::google::protobuf::Descriptor* ChannelRemovedNotification_descriptor_;   // 0x0000000141E77BD8
extern const ::google::protobuf::Descriptor* ReceivedInvitationAddedNotification_descriptor_;   // 0x0000000141E77BB8
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141E77C18
void sub_141174C80(void* pArg1, void* pArg2);   // 0x0000000141174C80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto();   // 0x0000000141175090
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141174D10
void* sub_0000000141174D10(void* pArg1, void* pArg2)
{
    sub_141174C80(pArg1, pArg2);
    D2Object140BE58B0Strc* d; void* n; void* r;
    d = (D2Object140BE58B0Strc*)g_0000000141D20BC8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)g_0000000141D20BC8; } n = (void*)SubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = SubscribeResponse_default_instance_; } n = (void*)SubscribeResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)g_0000000141D20BD0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)g_0000000141D20BD0; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)((Deletable_00000001406A4420*)g_0000000141D20BC0); if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)((Deletable_00000001406A4420*)g_0000000141D20BC0); } n = (void*)GetStateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)g_0000000141D20BB0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)g_0000000141D20BB0; } n = (void*)GetStateResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)ChannelAddedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)ChannelAddedNotification_default_instance_; } n = (void*)ChannelAddedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)g_0000000141D20B98; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)g_0000000141D20B98; } n = (void*)ChannelRemovedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)ReceivedInvitationAddedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)ReceivedInvitationAddedNotification_default_instance_; } n = (void*)ReceivedInvitationAddedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = (D2Object140BE58B0Strc*)ReceivedInvitationRemovedNotification_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fchannel_membership_service_2eproto(); d = (D2Object140BE58B0Strc*)ReceivedInvitationRemovedNotification_default_instance_; } n = (void*)ReceivedInvitationRemovedNotification_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
