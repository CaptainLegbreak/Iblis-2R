// Registers ten generated messages' default instances by name, building them on first use.
struct SendWhisperResponse { virtual ~SendWhisperResponse(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern void* g_0000000141E101B0;   // 0x0000000141E101B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E101A8;   // 0x0000000141E101A8
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* g_0000000141E101A0;   // 0x0000000141E101A0
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* SendWhisperRequest_default_instance_;   // 0x0000000141E10170
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* default_instance_;   // 0x0000000141E10178
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* SetTypingIndicatorRequest_default_instance_;   // 0x0000000141E10198
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141E101B8
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* g_0000000141E10188;   // 0x0000000141E10188
// iblis: differs the same default instance; the other unit names it by its own message type
extern SendWhisperResponse* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141E10180
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141E10190;   // 0x0000000141E10190
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SubscribeRequest_descriptor_;   // 0x0000000141F676B0
extern void* SubscribeResponse_descriptor_;   // 0x0000000141F67668
extern void* UnsubscribeRequest_descriptor_;   // 0x0000000141F67648
extern void* SendWhisperRequest_descriptor_;   // 0x0000000141F67690
extern void* SendWhisperResponse_descriptor_;   // 0x0000000141F67628
extern void* SetTypingIndicatorRequest_descriptor_;   // 0x0000000141F67678
extern void* AdvanceViewTimeRequest_descriptor_;   // 0x0000000141F676A8
extern void* AdvanceClearTimeRequest_descriptor_;   // 0x0000000141F67638
extern void* GetWhisperMessagesRequest_descriptor_;   // 0x0000000141F67640
extern void* GetWhisperMessagesResponse_descriptor_;   // 0x0000000141F67660
void sub_141258000(void* pArg1, void* pArg2);   // 0x0000000141258000
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto();   // 0x0000000141258470
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141258090
void* sub_0000000141258090(void* pArg1, void* pArg2)
{
    sub_141258000(pArg1, pArg2);
    SendWhisperResponse* d; void* n; void* r;
    d = (SendWhisperResponse*)g_0000000141E101B0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = (SendWhisperResponse*)g_0000000141E101B0; } n = SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (SendWhisperResponse*)g_0000000141E101A8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = (SendWhisperResponse*)g_0000000141E101A8; } n = SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101A0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141E101A0; } n = UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SendWhisperRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = SendWhisperRequest_default_instance_; } n = SendWhisperRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = default_instance_; } n = SendWhisperResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = SetTypingIndicatorRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = SetTypingIndicatorRequest_default_instance_; } n = SetTypingIndicatorRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = AdvanceViewTimeRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = AdvanceViewTimeRequest_default_instance_; } n = AdvanceViewTimeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10188; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141E10188; } n = AdvanceClearTimeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = GetWhisperMessagesRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = GetWhisperMessagesRequest_default_instance_; } n = GetWhisperMessagesRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = (SendWhisperResponse*)g_0000000141E10190; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = (SendWhisperResponse*)g_0000000141E10190; } n = GetWhisperMessagesResponse_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
