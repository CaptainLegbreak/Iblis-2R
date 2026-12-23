// protobuf_ShutdownFile for a generated .pb.cc: deletes each message type's default instance.
struct SendWhisperResponse
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
extern void* g_0000000141E101B0;   // 0x0000000141E101B0
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F676B8
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E101A8;   // 0x0000000141E101A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141F67650
extern SendWhisperResponse* g_0000000141E101A0;   // 0x0000000141E101A0
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F67698
extern SendWhisperResponse* SendWhisperRequest_default_instance_;   // 0x0000000141E10170
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendWhisperRequest_reflection_;   // 0x0000000141F67680
extern SendWhisperResponse* default_instance_;   // 0x0000000141E10178
extern const ::google::protobuf::internal::GeneratedMessageReflection* SendWhisperResponse_reflection_;   // 0x0000000141F67630
extern SendWhisperResponse* SetTypingIndicatorRequest_default_instance_;   // 0x0000000141E10198
extern const ::google::protobuf::internal::GeneratedMessageReflection* SetTypingIndicatorRequest_reflection_;   // 0x0000000141F67670
extern Deletable_0000000140714120* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141E101B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceViewTimeRequest_reflection_;   // 0x0000000141F676C8
extern SendWhisperResponse* g_0000000141E10188;   // 0x0000000141E10188
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceClearTimeRequest_reflection_;   // 0x0000000141F676A0
extern Deletable_0000000140714120* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141E10180
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetWhisperMessagesRequest_reflection_;   // 0x0000000141F67658
extern Deletable_0000000140714120* g_0000000141E10190;   // 0x0000000141E10190
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetWhisperMessagesResponse_reflection_;   // 0x0000000141F676C0

// 0x00000001412582A0
void sub_00000001412582A0()
{
    if ((SendWhisperResponse*)g_0000000141E101B0)
        ((SendWhisperResponse*)g_0000000141E101B0)->DeletingDestructor(1);
    if ((SendWhisperResponse*)SubscribeRequest_reflection_)
        ((SendWhisperResponse*)SubscribeRequest_reflection_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)((void*)g_0000000141E101A8))
        ((SendWhisperResponse*)((void*)g_0000000141E101A8))->DeletingDestructor(1);
    if ((SendWhisperResponse*)SubscribeResponse_reflection_)
        ((SendWhisperResponse*)SubscribeResponse_reflection_)->DeletingDestructor(1);
    if (g_0000000141E101A0)
        g_0000000141E101A0->DeletingDestructor(1);
    if ((SendWhisperResponse*)UnsubscribeRequest_reflection_)
        ((SendWhisperResponse*)UnsubscribeRequest_reflection_)->DeletingDestructor(1);
    if (SendWhisperRequest_default_instance_)
        SendWhisperRequest_default_instance_->DeletingDestructor(1);
    if ((SendWhisperResponse*)SendWhisperRequest_reflection_)
        ((SendWhisperResponse*)SendWhisperRequest_reflection_)->DeletingDestructor(1);
    if (default_instance_)
        default_instance_->DeletingDestructor(1);
    if ((SendWhisperResponse*)SendWhisperResponse_reflection_)
        ((SendWhisperResponse*)SendWhisperResponse_reflection_)->DeletingDestructor(1);
    if (SetTypingIndicatorRequest_default_instance_)
        SetTypingIndicatorRequest_default_instance_->DeletingDestructor(1);
    if ((SendWhisperResponse*)SetTypingIndicatorRequest_reflection_)
        ((SendWhisperResponse*)SetTypingIndicatorRequest_reflection_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)AdvanceViewTimeRequest_default_instance_)
        ((SendWhisperResponse*)AdvanceViewTimeRequest_default_instance_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)AdvanceViewTimeRequest_reflection_)
        ((SendWhisperResponse*)AdvanceViewTimeRequest_reflection_)->DeletingDestructor(1);
    if (g_0000000141E10188)
        g_0000000141E10188->DeletingDestructor(1);
    if ((SendWhisperResponse*)AdvanceClearTimeRequest_reflection_)
        ((SendWhisperResponse*)AdvanceClearTimeRequest_reflection_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)GetWhisperMessagesRequest_default_instance_)
        ((SendWhisperResponse*)GetWhisperMessagesRequest_default_instance_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)GetWhisperMessagesRequest_reflection_)
        ((SendWhisperResponse*)GetWhisperMessagesRequest_reflection_)->DeletingDestructor(1);
    if ((SendWhisperResponse*)((void*)g_0000000141E10190))
        ((SendWhisperResponse*)((void*)g_0000000141E10190))->DeletingDestructor(1);
    if ((SendWhisperResponse*)GetWhisperMessagesResponse_reflection_)
        ((SendWhisperResponse*)GetWhisperMessagesResponse_reflection_)->DeletingDestructor(1);
}
