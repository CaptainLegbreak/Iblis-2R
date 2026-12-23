// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_000000014125F150 { virtual ~Deletable_000000014125F150(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_000000014125F150* g_0000000141E101E8;   // 0x0000000141E101E8
extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0
extern Deletable_000000014125F150* g_0000000141E101E0;   // 0x0000000141E101E0
extern Deletable_000000014125F150* g_0000000141E101F0;   // 0x0000000141E101F0
extern Deletable_000000014125F150* GetStateResponse_default_instance_;   // 0x0000000141E101C8
extern Deletable_000000014125F150* AddRecentPlayersRequest_default_instance_;   // 0x0000000141E101D8
extern Deletable_000000014125F150* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141E101D0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F67728
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141F676E8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F676D8
extern const ::google::protobuf::Descriptor* GetStateRequest_descriptor_;   // 0x0000000141F67700
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141F67730
extern const ::google::protobuf::Descriptor* AddRecentPlayersRequest_descriptor_;   // 0x0000000141F676D0
extern const ::google::protobuf::Descriptor* ClearRecentPlayersRequest_descriptor_;   // 0x0000000141F67708
void sub_14125EF40(void* pArg1, void* pArg2);   // 0x000000014125EF40
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto();   // 0x000000014125F2A0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014125EFD0
void* sub_000000014125EFD0(void* pArg1, void* pArg2)
{
    sub_14125EF40(pArg1, pArg2);
    Deletable_000000014125F150* d; void* n; void* r;
    d = g_0000000141E101E8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101E8; } n = (void*)SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = SubscribeResponse_default_instance_; } n = (void*)SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101E0; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101F0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141E101F0; } n = (void*)GetStateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = GetStateResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = GetStateResponse_default_instance_; } n = (void*)GetStateResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = AddRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = AddRecentPlayersRequest_default_instance_; } n = (void*)AddRecentPlayersRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = ClearRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = ClearRecentPlayersRequest_default_instance_; } n = (void*)ClearRecentPlayersRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
