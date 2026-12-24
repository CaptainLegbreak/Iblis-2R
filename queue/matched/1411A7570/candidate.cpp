// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411A7570
{
    virtual ~Deletable_00000001411A7570();
};

extern Deletable_00000001411A7570* g_0000000141D20DC8;   // 0x0000000141D20DC8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E780B8
extern Deletable_00000001411A7570* SubscribeResponse_default_instance_;   // 0x0000000141D20DE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141E78050
extern Deletable_00000001411A7570* g_0000000141D20DE0;   // 0x0000000141D20DE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E78098
extern Deletable_00000001411A7570* g_0000000141D20DD0;   // 0x0000000141D20DD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateRequest_reflection_;   // 0x0000000141E78090
extern Deletable_00000001411A7570* GetStateResponse_default_instance_;   // 0x0000000141D20DB8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141E78068
extern Deletable_00000001411A7570* BlockPlayerRequest_default_instance_;   // 0x0000000141D20DC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockPlayerRequest_reflection_;   // 0x0000000141E78088
extern Deletable_00000001411A7570* UnblockPlayerRequest_default_instance_;   // 0x0000000141D20DD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerRequest_reflection_;   // 0x0000000141E780A0

// 0x00000001411A7570
void sub_00000001411A7570()
{
    delete g_0000000141D20DC8;
    delete ((Deletable_00000001411A7570*)SubscribeRequest_reflection_);
    delete SubscribeResponse_default_instance_;
    delete ((Deletable_00000001411A7570*)SubscribeResponse_reflection_);
    delete g_0000000141D20DE0;
    delete ((Deletable_00000001411A7570*)UnsubscribeRequest_reflection_);
    delete g_0000000141D20DD0;
    delete ((Deletable_00000001411A7570*)GetStateRequest_reflection_);
    delete GetStateResponse_default_instance_;
    delete ((Deletable_00000001411A7570*)GetStateResponse_reflection_);
    delete BlockPlayerRequest_default_instance_;
    delete ((Deletable_00000001411A7570*)BlockPlayerRequest_reflection_);
    delete UnblockPlayerRequest_default_instance_;
    delete ((Deletable_00000001411A7570*)UnblockPlayerRequest_reflection_);
}
