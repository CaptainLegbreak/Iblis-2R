// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_000000014122BDE0 { virtual ~Deletable_000000014122BDE0(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_000000014122BDE0* g_0000000141E0FFE8;   // 0x0000000141E0FFE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* SubscribeResponse_default_instance_;   // 0x0000000141E0FFE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* g_0000000141E0FFF8;   // 0x0000000141E0FFF8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* g_0000000141E0FFF0;   // 0x0000000141E0FFF0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* GetStateResponse_default_instance_;   // 0x0000000141E10010
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* BlockPlayerRequest_default_instance_;   // 0x0000000141E10008
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014122BDE0* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SubscribeRequest_descriptor_;   // 0x0000000141F67318
extern void* SubscribeResponse_descriptor_;   // 0x0000000141F672D0
extern void* UnsubscribeRequest_descriptor_;   // 0x0000000141F672B8
extern void* GetStateRequest_descriptor_;   // 0x0000000141F672F0
extern void* GetStateResponse_descriptor_;   // 0x0000000141F67320
extern void* BlockPlayerRequest_descriptor_;   // 0x0000000141F672E0
extern void* UnblockPlayerRequest_descriptor_;   // 0x0000000141F672C8
void sub_14122BBD0(void* pArg1, void* pArg2);   // 0x000000014122BBD0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto();   // 0x000000014122BF30
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014122BC60
void* sub_000000014122BC60(void* pArg1, void* pArg2)
{
    sub_14122BBD0(pArg1, pArg2);
    Deletable_000000014122BDE0* d; void* n; void* r;
    d = g_0000000141E0FFE8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141E0FFE8; } n = SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = SubscribeResponse_default_instance_; } n = SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FFF8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141E0FFF8; } n = UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E0FFF0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141E0FFF0; } n = GetStateRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = GetStateResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = GetStateResponse_default_instance_; } n = GetStateResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = BlockPlayerRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = BlockPlayerRequest_default_instance_; } n = BlockPlayerRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = UnblockPlayerRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = UnblockPlayerRequest_default_instance_; } n = UnblockPlayerRequest_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
