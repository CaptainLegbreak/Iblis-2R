// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_00000001412451C0 { virtual ~Deletable_00000001412451C0(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_00000001412451C0* g_0000000141E100E0;   // 0x0000000141E100E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100F8;   // 0x0000000141E100F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100D0;   // 0x0000000141E100D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100E8;   // 0x0000000141E100E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100F0;   // 0x0000000141E100F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100C8;   // 0x0000000141E100C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412451C0* g_0000000141E100D8;   // 0x0000000141E100D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* FriendAddedNotification_descriptor_;   // 0x0000000141F674D8
extern void* FriendRemovedNotification_descriptor_;   // 0x0000000141F674C8
extern void* ReceivedInvitationAddedNotification_descriptor_;   // 0x0000000141F674A0
extern void* ReceivedInvitationRemovedNotification_descriptor_;   // 0x0000000141F674F0
extern void* SentInvitationAddedNotification_descriptor_;   // 0x0000000141F674D0
extern void* SentInvitationRemovedNotification_descriptor_;   // 0x0000000141F67510
extern void* UpdateFriendStateNotification_descriptor_;   // 0x0000000141F674B8
void sub_141244FB0(void* pArg1, void* pArg2);   // 0x0000000141244FB0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto();   // 0x0000000141245310
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141245040
void* sub_0000000141245040(void* pArg1, void* pArg2)
{
    sub_141244FB0(pArg1, pArg2);
    Deletable_00000001412451C0* d; void* n; void* r;
    d = g_0000000141E100E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100E0; } n = FriendAddedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100F8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100F8; } n = FriendRemovedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100D0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100D0; } n = ReceivedInvitationAddedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100E8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100E8; } n = ReceivedInvitationRemovedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100F0; } n = SentInvitationAddedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100C8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100C8; } n = SentInvitationRemovedNotification_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E100D8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2ffriends_listener_2eproto(); d = g_0000000141E100D8; } n = UpdateFriendStateNotification_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
