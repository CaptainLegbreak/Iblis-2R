// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B7F80
{
    virtual ~Deletable_00000001412B7F80();
};

extern Deletable_00000001412B7F80* g_0000000141E10500;   // 0x0000000141E10500
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersAddedNotification_reflection_;   // 0x0000000141F67E20
extern Deletable_00000001412B7F80* g_0000000141E10508;   // 0x0000000141E10508
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersRemovedNotification_reflection_;   // 0x0000000141F67E08

// 0x00000001412B7F80
void sub_00000001412B7F80()
{
    delete g_0000000141E10500;
    delete ((Deletable_00000001412B7F80*)RecentPlayersAddedNotification_reflection_);
    delete g_0000000141E10508;
    delete ((Deletable_00000001412B7F80*)RecentPlayersRemovedNotification_reflection_);
}
