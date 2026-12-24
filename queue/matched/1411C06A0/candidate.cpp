// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_00000001411C0820 { virtual ~Deletable_00000001411C0820(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001411C0820* g_0000000141D20EC0;   // 0x0000000141D20EC0
extern Deletable_00000001411C0820* g_0000000141D20ED0;   // 0x0000000141D20ED0
extern Deletable_00000001411C0820* g_0000000141D20EA8;   // 0x0000000141D20EA8
extern Deletable_00000001411C0820* g_0000000141D20EB8;   // 0x0000000141D20EB8
extern Deletable_00000001411C0820* g_0000000141D20EC8;   // 0x0000000141D20EC8
extern Deletable_00000001411C0820* g_0000000141D20EA0;   // 0x0000000141D20EA0
extern Deletable_00000001411C0820* g_0000000141D20EB0;   // 0x0000000141D20EB0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* FriendAddedNotification_descriptor_;   // 0x0000000141E78268
extern const ::google::protobuf::Descriptor* FriendRemovedNotification_descriptor_;   // 0x0000000141E78258
extern const ::google::protobuf::Descriptor* ReceivedInvitationAddedNotification_descriptor_;   // 0x0000000141E78230
extern const ::google::protobuf::Descriptor* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141E78280
extern const ::google::protobuf::Descriptor* SentInvitationAddedNotification_descriptor_;   // 0x0000000141E78260
extern const ::google::protobuf::Descriptor* SentInvitationRemovedNotification_descriptor_;   // 0x0000000141E782A0
extern const ::google::protobuf::Descriptor* UpdateFriendStateNotification_descriptor_;   // 0x0000000141E78248
void sub_1411C0610(void* pArg1, void* pArg2);   // 0x00000001411C0610
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto();   // 0x00000001411C0970
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411C06A0
void* sub_00000001411C06A0(void* pArg1, void* pArg2)
{
    sub_1411C0610(pArg1, pArg2);
    Deletable_00000001411C0820* d; void* n; void* r;
    d = g_0000000141D20EC0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EC0; } n = (void*)FriendAddedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20ED0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20ED0; } n = (void*)FriendRemovedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20EA8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EA8; } n = (void*)ReceivedInvitationAddedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20EB8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EB8; } n = (void*)ReceivedInvitationRemovedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20EC8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EC8; } n = (void*)SentInvitationAddedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20EA0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EA0; } n = (void*)SentInvitationRemovedNotification_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20EB0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141D20EB0; } n = (void*)UpdateFriendStateNotification_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
