// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014122B170
{
    virtual ~Deletable_000000014122B170();
};

extern Deletable_000000014122B170* g_0000000141D212B0;   // 0x0000000141D212B0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerAddedNotification_reflection_;   // 0x0000000141E78B40
extern Deletable_000000014122B170* g_0000000141D212B8;   // 0x0000000141D212B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BlockedPlayerRemovedNotification_reflection_;   // 0x0000000141E78B30

// 0x000000014122B170
void sub_000000014122B170()
{
    delete g_0000000141D212B0;
    delete ((Deletable_000000014122B170*)BlockedPlayerAddedNotification_reflection_);
    delete g_0000000141D212B8;
    delete ((Deletable_000000014122B170*)BlockedPlayerRemovedNotification_reflection_);
}
