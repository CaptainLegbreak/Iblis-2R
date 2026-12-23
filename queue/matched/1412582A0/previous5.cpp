// protobuf_ShutdownFile for a generated .pb.cc: deletes each message type's default instance.
struct Message_141259BC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
extern void* g_0000000141E101B0;   // 0x0000000141E101B0
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
extern Message_141259BC0* SubscribeRequest_reflection_;   // 0x0000000141F676B8
struct Deletable_0000000140714120;
extern Deletable_0000000140714120* g_0000000141E101A8;   // 0x0000000141E101A8
extern Message_141259BC0* SubscribeResponse_reflection_;   // 0x0000000141F67650
extern Message_141259BC0* g_0000000141E101A0;   // 0x0000000141E101A0
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
extern Message_141259BC0* UnsubscribeRequest_reflection_;   // 0x0000000141F67698
extern Message_141259BC0* SendWhisperRequest_default_instance_;   // 0x0000000141E10170
extern Message_141259BC0* SendWhisperRequest_reflection_;   // 0x0000000141F67680
extern Message_141259BC0* default_instance_;   // 0x0000000141E10178
extern Message_141259BC0* SendWhisperResponse_reflection_;   // 0x0000000141F67630
extern Message_141259BC0* SetTypingIndicatorRequest_default_instance_;   // 0x0000000141E10198
extern Message_141259BC0* SetTypingIndicatorRequest_reflection_;   // 0x0000000141F67670
extern Deletable_0000000140714120* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141E101B8
extern Message_141259BC0* AdvanceViewTimeRequest_reflection_;   // 0x0000000141F676C8
extern Message_141259BC0* g_0000000141E10188;   // 0x0000000141E10188
// iblis: differs each default instance is deleted through its virtual destructor, whatever its message type
extern Message_141259BC0* AdvanceClearTimeRequest_reflection_;   // 0x0000000141F676A0
extern Deletable_0000000140714120* GetWhisperMessagesRequest_default_instance_;   // 0x0000000141E10180
extern Message_141259BC0* GetWhisperMessagesRequest_reflection_;   // 0x0000000141F67658
extern Deletable_0000000140714120* g_0000000141E10190;   // 0x0000000141E10190
extern Message_141259BC0* GetWhisperMessagesResponse_reflection_;   // 0x0000000141F676C0

// 0x00000001412582A0
void sub_00000001412582A0()
{
    if ((Message_141259BC0*)g_0000000141E101B0)
        ((Message_141259BC0*)g_0000000141E101B0)->DeletingDestructor(1);
    if (SubscribeRequest_reflection_)
        SubscribeRequest_reflection_->DeletingDestructor(1);
    if ((Message_141259BC0*)((void*)g_0000000141E101A8))
        ((Message_141259BC0*)((void*)g_0000000141E101A8))->DeletingDestructor(1);
    if (SubscribeResponse_reflection_)
        SubscribeResponse_reflection_->DeletingDestructor(1);
    if (g_0000000141E101A0)
        g_0000000141E101A0->DeletingDestructor(1);
    if (UnsubscribeRequest_reflection_)
        UnsubscribeRequest_reflection_->DeletingDestructor(1);
    if (SendWhisperRequest_default_instance_)
        SendWhisperRequest_default_instance_->DeletingDestructor(1);
    if (SendWhisperRequest_reflection_)
        SendWhisperRequest_reflection_->DeletingDestructor(1);
    if (default_instance_)
        default_instance_->DeletingDestructor(1);
    if (SendWhisperResponse_reflection_)
        SendWhisperResponse_reflection_->DeletingDestructor(1);
    if (SetTypingIndicatorRequest_default_instance_)
        SetTypingIndicatorRequest_default_instance_->DeletingDestructor(1);
    if (SetTypingIndicatorRequest_reflection_)
        SetTypingIndicatorRequest_reflection_->DeletingDestructor(1);
    if ((Message_141259BC0*)AdvanceViewTimeRequest_default_instance_)
        ((Message_141259BC0*)AdvanceViewTimeRequest_default_instance_)->DeletingDestructor(1);
    if (AdvanceViewTimeRequest_reflection_)
        AdvanceViewTimeRequest_reflection_->DeletingDestructor(1);
    if (g_0000000141E10188)
        g_0000000141E10188->DeletingDestructor(1);
    if (AdvanceClearTimeRequest_reflection_)
        AdvanceClearTimeRequest_reflection_->DeletingDestructor(1);
    if ((Message_141259BC0*)GetWhisperMessagesRequest_default_instance_)
        ((Message_141259BC0*)GetWhisperMessagesRequest_default_instance_)->DeletingDestructor(1);
    if (GetWhisperMessagesRequest_reflection_)
        GetWhisperMessagesRequest_reflection_->DeletingDestructor(1);
    if ((Message_141259BC0*)((void*)g_0000000141E10190))
        ((Message_141259BC0*)((void*)g_0000000141E10190))->DeletingDestructor(1);
    if (GetWhisperMessagesResponse_reflection_)
        GetWhisperMessagesResponse_reflection_->DeletingDestructor(1);
}
