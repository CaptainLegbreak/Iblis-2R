// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411DE4C0
{
    virtual ~Deletable_00000001411DE4C0();
};

extern Deletable_00000001411DE4C0* ChannelStateChangedNotification_default_instance_;   // 0x0000000141D20FF0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelStateChangedNotification_reflection_;   // 0x0000000141E784F0
extern Deletable_00000001411DE4C0* MemberAddedNotification_default_instance_;   // 0x0000000141D20FD8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberAddedNotification_reflection_;   // 0x0000000141E78508
extern Deletable_00000001411DE4C0* MemberRemovedNotification_default_instance_;   // 0x0000000141D20FD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRemovedNotification_reflection_;   // 0x0000000141E78500
extern Deletable_00000001411DE4C0* MemberStateChangedNotification_default_instance_;   // 0x0000000141D20FE0
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberStateChangedNotification_reflection_;   // 0x0000000141E784E0
extern Deletable_00000001411DE4C0* MemberRoleChangedNotification_default_instance_;   // 0x0000000141D20FE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemberRoleChangedNotification_reflection_;   // 0x0000000141E784D8

// 0x00000001411DE4C0
void sub_00000001411DE4C0()
{
    delete ChannelStateChangedNotification_default_instance_;
    delete ((Deletable_00000001411DE4C0*)ChannelStateChangedNotification_reflection_);
    delete MemberAddedNotification_default_instance_;
    delete ((Deletable_00000001411DE4C0*)MemberAddedNotification_reflection_);
    delete MemberRemovedNotification_default_instance_;
    delete ((Deletable_00000001411DE4C0*)MemberRemovedNotification_reflection_);
    delete MemberStateChangedNotification_default_instance_;
    delete ((Deletable_00000001411DE4C0*)MemberStateChangedNotification_reflection_);
    delete MemberRoleChangedNotification_default_instance_;
    delete ((Deletable_00000001411DE4C0*)MemberRoleChangedNotification_reflection_);
}
