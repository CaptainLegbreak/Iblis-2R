// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141233430
{
    virtual ~Deletable_0000000141233430();
};

extern Deletable_0000000141233430* g_0000000141D212E0;   // 0x0000000141D212E0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersAddedNotification_reflection_;   // 0x0000000141E78BB0
extern Deletable_0000000141233430* g_0000000141D212D8;   // 0x0000000141D212D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersRemovedNotification_reflection_;   // 0x0000000141E78B98

// 0x0000000141233430
void sub_0000000141233430()
{
    delete g_0000000141D212E0;
    delete ((Deletable_0000000141233430*)RecentPlayersAddedNotification_reflection_);
    delete g_0000000141D212D8;
    delete ((Deletable_0000000141233430*)RecentPlayersRemovedNotification_reflection_);
}
