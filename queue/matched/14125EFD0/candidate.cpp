// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_000000014125F150 { virtual ~Deletable_000000014125F150(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_000000014125F150* g_0000000141E101E8;   // 0x0000000141E101E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* g_0000000141E101E0;   // 0x0000000141E101E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* g_0000000141E101F0;   // 0x0000000141E101F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* GetStateResponse_default_instance_;   // 0x0000000141E101C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* AddRecentPlayersRequest_default_instance_;   // 0x0000000141E101D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014125F150* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141E101D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SubscribeRequest_descriptor_;   // 0x0000000141F67728
extern void* SubscribeResponse_descriptor_;   // 0x0000000141F676E8
extern void* UnsubscribeRequest_descriptor_;   // 0x0000000141F676D8
extern void* GetStateRequest_descriptor_;   // 0x0000000141F67700
extern void* GetStateResponse_descriptor_;   // 0x0000000141F67730
extern void* AddRecentPlayersRequest_descriptor_;   // 0x0000000141F676D0
extern void* ClearRecentPlayersRequest_descriptor_;   // 0x0000000141F67708
void sub_14125EF40(void* pArg1, void* pArg2);   // 0x000000014125EF40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto();   // 0x000000014125F2A0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014125EFD0
void* sub_000000014125EFD0(void* pArg1, void* pArg2)
{
    sub_14125EF40(pArg1, pArg2);
    Deletable_000000014125F150* d; void* n; void* r;
    d = g_0000000141E101E8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101E8; } n = SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = SubscribeResponse_default_instance_; } n = SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101E0; } n = UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101F0; } n = GetStateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = GetStateResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = GetStateResponse_default_instance_; } n = GetStateResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = AddRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = AddRecentPlayersRequest_default_instance_; } n = AddRecentPlayersRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ClearRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = ClearRecentPlayersRequest_default_instance_; } n = ClearRecentPlayersRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
