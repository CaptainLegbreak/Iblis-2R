// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411CE2F0
{
    virtual ~Deletable_00000001411CE2F0();
};

extern Deletable_00000001411CE2F0* Target_default_instance_;   // 0x0000000141D20F28
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Target_reflection_;   // 0x0000000141E78378
extern Deletable_00000001411CE2F0* TargetIdentity_default_instance_;   // 0x0000000141D20F30
extern const ::google::protobuf::internal::GeneratedMessageReflection* TargetIdentity_reflection_;   // 0x0000000141E78350
extern Deletable_00000001411CE2F0* Subscription_default_instance_;   // 0x0000000141D20F20
extern const ::google::protobuf::internal::GeneratedMessageReflection* Subscription_reflection_;   // 0x0000000141E78358
extern Deletable_00000001411CE2F0* Notification_default_instance_;   // 0x0000000141D20F18
extern const ::google::protobuf::internal::GeneratedMessageReflection* Notification_reflection_;   // 0x0000000141E78380

// 0x00000001411CE2F0
void sub_00000001411CE2F0()
{
    delete Target_default_instance_;
    delete ((Deletable_00000001411CE2F0*)Target_reflection_);
    delete TargetIdentity_default_instance_;
    delete ((Deletable_00000001411CE2F0*)TargetIdentity_reflection_);
    delete Subscription_default_instance_;
    delete ((Deletable_00000001411CE2F0*)Subscription_reflection_);
    delete Notification_default_instance_;
    delete ((Deletable_00000001411CE2F0*)Notification_reflection_);
}
