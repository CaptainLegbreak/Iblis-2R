// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014122BDE0
{
    virtual ~Deletable_000000014122BDE0();
};

extern Deletable_000000014122BDE0* g_0000000141E0FFE8;   // 0x0000000141E0FFE8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141F67328
extern Deletable_000000014122BDE0* SubscribeResponse_default_instance_;   // 0x0000000141E0FFE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141F672C0
extern Deletable_000000014122BDE0* g_0000000141E0FFF8;   // 0x0000000141E0FFF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141F67308
extern Deletable_000000014122BDE0* g_0000000141E0FFF0;   // 0x0000000141E0FFF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateRequest_reflection_;   // 0x0000000141F67300
extern Deletable_000000014122BDE0* GetStateResponse_default_instance_;   // 0x0000000141E10010
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetStateResponse_reflection_;   // 0x0000000141F672D8
extern Deletable_000000014122BDE0* BlockPlayerRequest_default_instance_;   // 0x0000000141E10008
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockPlayerRequest_reflection_;   // 0x0000000141F672F8
extern Deletable_000000014122BDE0* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnblockPlayerRequest_reflection_;   // 0x0000000141F67310

// 0x000000014122BDE0
void sub_000000014122BDE0()
{
    delete g_0000000141E0FFE8;
    delete ((Deletable_000000014122BDE0*)SubscribeRequest_reflection_);
    delete SubscribeResponse_default_instance_;
    delete ((Deletable_000000014122BDE0*)SubscribeResponse_reflection_);
    delete g_0000000141E0FFF8;
    delete ((Deletable_000000014122BDE0*)UnsubscribeRequest_reflection_);
    delete g_0000000141E0FFF0;
    delete ((Deletable_000000014122BDE0*)GetStateRequest_reflection_);
    delete GetStateResponse_default_instance_;
    delete ((Deletable_000000014122BDE0*)GetStateResponse_reflection_);
    delete BlockPlayerRequest_default_instance_;
    delete ((Deletable_000000014122BDE0*)BlockPlayerRequest_reflection_);
    delete UnblockPlayerRequest_default_instance_;
    delete ((Deletable_000000014122BDE0*)UnblockPlayerRequest_reflection_);
}
