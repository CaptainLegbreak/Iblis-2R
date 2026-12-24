// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411DA7B0
{
    virtual ~Deletable_00000001411DA7B0();
};

extern Deletable_00000001411DA7B0* g_0000000141D20FB0;   // 0x0000000141D20FB0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E784C8
extern Deletable_00000001411DA7B0* SubscribeResponse_default_instance_;   // 0x0000000141D20F98
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141E78470
extern Deletable_00000001411DA7B0* g_0000000141D20FB8;   // 0x0000000141D20FB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E784A8
extern Deletable_00000001411DA7B0* g_0000000141D20FA8;   // 0x0000000141D20FA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateRequest_reflection_;   // 0x0000000141E784A0
extern Deletable_00000001411DA7B0* GetStateResponse_default_instance_;   // 0x0000000141D20FA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141E78480
extern Deletable_00000001411DA7B0* AddRecentPlayersRequest_default_instance_;   // 0x0000000141D20FC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AddRecentPlayersRequest_reflection_;   // 0x0000000141E784D0
extern Deletable_00000001411DA7B0* ClearRecentPlayersRequest_default_instance_;   // 0x0000000141D20FC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClearRecentPlayersRequest_reflection_;   // 0x0000000141E784B0

// 0x00000001411DA7B0
void sub_00000001411DA7B0()
{
    delete g_0000000141D20FB0;
    delete ((Deletable_00000001411DA7B0*)SubscribeRequest_reflection_);
    delete SubscribeResponse_default_instance_;
    delete ((Deletable_00000001411DA7B0*)SubscribeResponse_reflection_);
    delete g_0000000141D20FB8;
    delete ((Deletable_00000001411DA7B0*)UnsubscribeRequest_reflection_);
    delete g_0000000141D20FA8;
    delete ((Deletable_00000001411DA7B0*)GetStateRequest_reflection_);
    delete GetStateResponse_default_instance_;
    delete ((Deletable_00000001411DA7B0*)GetStateResponse_reflection_);
    delete AddRecentPlayersRequest_default_instance_;
    delete ((Deletable_00000001411DA7B0*)AddRecentPlayersRequest_reflection_);
    delete ClearRecentPlayersRequest_default_instance_;
    delete ((Deletable_00000001411DA7B0*)ClearRecentPlayersRequest_reflection_);
}
