// Registers ten generated messages' default instances by name, building them on first use.
struct Deletable_00000001406A4420 { virtual ~Deletable_00000001406A4420(); };
struct Owned_1406A91E0 { virtual ~Owned_1406A91E0(); };
extern Deletable_00000001406A4420* g_141D20F78;   // 0x0000000141D20F78
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_0000000141D20F88;   // 0x0000000141D20F88
extern Deletable_00000001406A4420* g_141D20F90;   // 0x0000000141D20F90
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20F48;   // 0x0000000141D20F48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20F50;   // 0x0000000141D20F50
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* g_141D20F60;   // 0x0000000141D20F60
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141D20F80
extern Deletable_00000001406A4420* g_141D20F70;   // 0x0000000141D20F70
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001406A4420* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141D20F58
extern Deletable_00000001406A4420* g_0000000141D20F68;   // 0x0000000141D20F68
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141E78440
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141E783F8
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141E783D8
extern const ::google::protobuf::Descriptor* SendWhisperRequest_descriptor_;   // 0x0000000141E78420
extern const ::google::protobuf::Descriptor* SendWhisperResponse_descriptor_;   // 0x0000000141E783B8
extern const ::google::protobuf::Descriptor* SetTypingIndicatorRequest_descriptor_;   // 0x0000000141E78408
extern const ::google::protobuf::Descriptor* AdvanceViewTimeRequest_descriptor_;   // 0x0000000141E78438
extern const ::google::protobuf::Descriptor* AdvanceClearTimeRequest_descriptor_;   // 0x0000000141E783C8
extern const ::google::protobuf::Descriptor* GetWhisperMessagesRequest_descriptor_;   // 0x0000000141E783D0
extern const ::google::protobuf::Descriptor* GetWhisperMessagesResponse_descriptor_;   // 0x0000000141E783F0
void sub_1411D3660(void* pArg1, void* pArg2);   // 0x00000001411D3660
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto();   // 0x00000001411D3AD0
void* sub_1409F0070();   // 0x00000001409F0070
void* sub_1409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411D36F0
void* sub_00000001411D36F0(void* pArg1, void* pArg2)
{
    sub_1411D3660(pArg1, pArg2);
    Deletable_00000001406A4420* d; void* n; void* r;
    d = g_141D20F78; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F78; } n = (void*)SubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20F88; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141D20F88; } n = (void*)SubscribeResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20F90; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F90; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20F48; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F48; } n = (void*)SendWhisperRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20F50; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F50; } n = (void*)SendWhisperResponse_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20F60; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F60; } n = (void*)SetTypingIndicatorRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = AdvanceViewTimeRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = AdvanceViewTimeRequest_default_instance_; } n = (void*)AdvanceViewTimeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_141D20F70; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141D20F70; } n = (void*)AdvanceClearTimeRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = GetWhisperMessagesRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = GetWhisperMessagesRequest_default_instance_; } n = (void*)GetWhisperMessagesRequest_descriptor_; r = sub_1409F0070(); sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
    d = g_0000000141D20F68; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141D20F68; } n = (void*)GetWhisperMessagesResponse_descriptor_; r = sub_1409F0070(); return sub_1409F03A0(r, n, reinterpret_cast<Owned_1406A91E0*>(d));
}
