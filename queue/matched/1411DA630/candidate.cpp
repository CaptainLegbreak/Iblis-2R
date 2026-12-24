// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_00000001411DA7B0 { virtual ~Deletable_00000001411DA7B0(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001411DA7B0* g_0000000141D20FB0;   // 0x0000000141D20FB0
extern Deletable_00000001411DA7B0* SubscribeResponse_default_instance_;   // 0x0000000141D20F98
extern Deletable_00000001411DA7B0* g_0000000141D20FB8;   // 0x0000000141D20FB8
extern Deletable_00000001411DA7B0* g_0000000141D20FA8;   // 0x0000000141D20FA8
extern Deletable_00000001411DA7B0* GetStateResponse_default_instance_;   // 0x0000000141D20FA0
extern Deletable_00000001411DA7B0* AddRecentPlayersRequest_default_instance_;   // 0x0000000141D20FC0
extern Deletable_00000001411DA7B0* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141D20FC8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E784B8
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141E78478
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E78468
extern const ::google::protobuf::Descriptor* GetStateRequest_descriptor_;   // 0x0000000141E78490
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141E784C0
extern const ::google::protobuf::Descriptor* AddRecentPlayersRequest_descriptor_;   // 0x0000000141E78460
extern const ::google::protobuf::Descriptor* ClearRecentPlayersRequest_descriptor_;   // 0x0000000141E78498
void sub_1411DA5A0(void* pArg1, void* pArg2);   // 0x00000001411DA5A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto();   // 0x00000001411DA900
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411DA630
void* sub_00000001411DA630(void* pArg1, void* pArg2)
{
    sub_1411DA5A0(pArg1, pArg2);
    Deletable_00000001411DA7B0* d; void* n; void* r;
    d = g_0000000141D20FB0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141D20FB0; } n = (void*)SubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = SubscribeResponse_default_instance_; } n = (void*)SubscribeResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20FB8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141D20FB8; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20FA8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = g_0000000141D20FA8; } n = (void*)GetStateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = GetStateResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = GetStateResponse_default_instance_; } n = (void*)GetStateResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = AddRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = AddRecentPlayersRequest_default_instance_; } n = (void*)AddRecentPlayersRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = ClearRecentPlayersRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2frecent_players_service_2eproto(); d = ClearRecentPlayersRequest_default_instance_; } n = (void*)ClearRecentPlayersRequest_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
