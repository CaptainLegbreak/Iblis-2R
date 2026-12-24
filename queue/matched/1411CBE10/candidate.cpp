// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411CBE10
{
    virtual ~Deletable_00000001411CBE10();
};

extern Deletable_00000001411CBE10* SubscribeRequest_default_instance_;   // 0x0000000141D20F10
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeRequest_reflection_;   // 0x0000000141E78340
extern Deletable_00000001411CBE10* UnsubscribeRequest_default_instance_;   // 0x0000000141D20F00
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsubscribeRequest_reflection_;   // 0x0000000141E78330
extern Deletable_00000001411CBE10* PublishRequest_default_instance_;   // 0x0000000141D20F08
extern const ::google::protobuf::internal::GeneratedMessageReflection* PublishRequest_reflection_;   // 0x0000000141E78318

// 0x00000001411CBE10
void sub_00000001411CBE10()
{
    delete SubscribeRequest_default_instance_;
    delete ((Deletable_00000001411CBE10*)SubscribeRequest_reflection_);
    delete UnsubscribeRequest_default_instance_;
    delete ((Deletable_00000001411CBE10*)UnsubscribeRequest_reflection_);
    delete PublishRequest_default_instance_;
    delete ((Deletable_00000001411CBE10*)PublishRequest_reflection_);
}
