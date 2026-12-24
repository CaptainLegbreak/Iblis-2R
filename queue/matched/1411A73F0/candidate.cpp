// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_00000001411A7570 { virtual ~Deletable_00000001411A7570(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001411A7570* g_0000000141D20DC8;   // 0x0000000141D20DC8
extern Deletable_00000001411A7570* SubscribeResponse_default_instance_;   // 0x0000000141D20DE8
extern Deletable_00000001411A7570* g_0000000141D20DE0;   // 0x0000000141D20DE0
extern Deletable_00000001411A7570* g_0000000141D20DD0;   // 0x0000000141D20DD0
extern Deletable_00000001411A7570* GetStateResponse_default_instance_;   // 0x0000000141D20DB8
extern Deletable_00000001411A7570* BlockPlayerRequest_default_instance_;   // 0x0000000141D20DC0
extern Deletable_00000001411A7570* UnblockPlayerRequest_default_instance_;   // 0x0000000141D20DD8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E780A8
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141E78060
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E78048
extern const ::google::protobuf::Descriptor* GetStateRequest_descriptor_;   // 0x0000000141E78080
extern const ::google::protobuf::Descriptor* GetStateResponse_descriptor_;   // 0x0000000141E780B0
extern const ::google::protobuf::Descriptor* BlockPlayerRequest_descriptor_;   // 0x0000000141E78070
extern const ::google::protobuf::Descriptor* UnblockPlayerRequest_descriptor_;   // 0x0000000141E78058
void sub_1411A7360(void* pArg1, void* pArg2);   // 0x00000001411A7360
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto();   // 0x00000001411A76C0
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411A73F0
void* sub_00000001411A73F0(void* pArg1, void* pArg2)
{
    sub_1411A7360(pArg1, pArg2);
    Deletable_00000001411A7570* d; void* n; void* r;
    d = g_0000000141D20DC8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141D20DC8; } n = (void*)SubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = SubscribeResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = SubscribeResponse_default_instance_; } n = (void*)SubscribeResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20DE0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141D20DE0; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20DD0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = g_0000000141D20DD0; } n = (void*)GetStateRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = GetStateResponse_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = GetStateResponse_default_instance_; } n = (void*)GetStateResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = BlockPlayerRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = BlockPlayerRequest_default_instance_; } n = (void*)BlockPlayerRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = UnblockPlayerRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto(); d = UnblockPlayerRequest_default_instance_; } n = (void*)UnblockPlayerRequest_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
