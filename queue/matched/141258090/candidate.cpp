// Registers ten generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E101B0;   // 0x0000000141E101B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E101A8;   // 0x0000000141E101A8
extern Deletable_0000000140714120* g_141E101A0;   // 0x0000000141E101A0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10170;   // 0x0000000141E10170
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10178;   // 0x0000000141E10178
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10198;   // 0x0000000141E10198
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141E101B8
extern Deletable_0000000140714120* g_141E10188;   // 0x0000000141E10188
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141E10180
extern Deletable_0000000140714120* g_0000000141E10190;   // 0x0000000141E10190
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SubscribeRequest_descriptor_;   // 0x0000000141F676B0
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141F67668
extern const ::google::protobuf::Descriptor* UnsubscribeRequest_descriptor_;   // 0x0000000141F67648
extern const ::google::protobuf::Descriptor* SendWhisperRequest_descriptor_;   // 0x0000000141F67690
extern const ::google::protobuf::Descriptor* SendWhisperResponse_descriptor_;   // 0x0000000141F67628
extern const ::google::protobuf::Descriptor* SetTypingIndicatorRequest_descriptor_;   // 0x0000000141F67678
extern const ::google::protobuf::Descriptor* AdvanceViewTimeRequest_descriptor_;   // 0x0000000141F676A8
extern const ::google::protobuf::Descriptor* AdvanceClearTimeRequest_descriptor_;   // 0x0000000141F67638
extern const ::google::protobuf::Descriptor* GetWhisperMessagesRequest_descriptor_;   // 0x0000000141F67640
extern const ::google::protobuf::Descriptor* GetWhisperMessagesResponse_descriptor_;   // 0x0000000141F67660
void sub_141258000(void* pArg1, void* pArg2);   // 0x0000000141258000
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto();   // 0x0000000141258470
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141258090
void* sub_0000000141258090(void* pArg1, void* pArg2)
{
    sub_141258000(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E101B0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E101B0; } n = (void*)SubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E101A8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141E101A8; } n = (void*)SubscribeResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101A0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E101A0; } n = (void*)UnsubscribeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10170; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E10170; } n = (void*)SendWhisperRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10178; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E10178; } n = (void*)SendWhisperResponse_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10198; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E10198; } n = (void*)SetTypingIndicatorRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = AdvanceViewTimeRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = AdvanceViewTimeRequest_default_instance_; } n = (void*)AdvanceViewTimeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10188; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_141E10188; } n = (void*)AdvanceClearTimeRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = GetWhisperMessagesRequest_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = GetWhisperMessagesRequest_default_instance_; } n = (void*)GetWhisperMessagesRequest_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E10190; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_service_2eproto(); d = g_0000000141E10190; } n = (void*)GetWhisperMessagesResponse_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
