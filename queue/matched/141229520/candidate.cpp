// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141229520
{
    virtual ~Deletable_0000000141229520();
};

extern Deletable_0000000141229520* SubscribeNotification_default_instance_;   // 0x0000000141D212A0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeNotification_reflection_;   // 0x0000000141E78B10
extern Deletable_0000000141229520* StateChangedNotification_default_instance_;   // 0x0000000141D212A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* StateChangedNotification_reflection_;   // 0x0000000141E78B28

// 0x0000000141229520
void sub_0000000141229520()
{
    delete SubscribeNotification_default_instance_;
    delete ((Deletable_0000000141229520*)SubscribeNotification_reflection_);
    delete StateChangedNotification_default_instance_;
    delete ((Deletable_0000000141229520*)StateChangedNotification_reflection_);
}
