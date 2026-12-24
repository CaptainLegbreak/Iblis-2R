// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141206720
{
    virtual ~Deletable_0000000141206720();
};

extern Deletable_0000000141206720* LogonCompleteNotification_default_instance_;   // 0x0000000141D21158
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonCompleteNotification_reflection_;   // 0x0000000141E78870
extern Deletable_0000000141206720* LogonQueueUpdateNotification_default_instance_;   // 0x0000000141D21160
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonQueueUpdateNotification_reflection_;   // 0x0000000141E78860
extern Deletable_0000000141206720* g_0000000141D21168;   // 0x0000000141D21168
extern const ::google::protobuf::internal::GeneratedMessageReflection* ExternalChallengeNotification_reflection_;   // 0x0000000141E78858

// 0x0000000141206720
void sub_0000000141206720()
{
    delete LogonCompleteNotification_default_instance_;
    delete ((Deletable_0000000141206720*)LogonCompleteNotification_reflection_);
    delete LogonQueueUpdateNotification_default_instance_;
    delete ((Deletable_0000000141206720*)LogonQueueUpdateNotification_reflection_);
    delete g_0000000141D21168;
    delete ((Deletable_0000000141206720*)ExternalChallengeNotification_reflection_);
}
