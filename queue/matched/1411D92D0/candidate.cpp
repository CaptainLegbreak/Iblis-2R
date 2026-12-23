// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411D92D0
{
    virtual ~Deletable_00000001411D92D0();
};

extern Deletable_00000001411D92D0* g_0000000141E0FC80;   // 0x0000000141E0FC80
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AddRecentPlayersOptions_reflection_;   // 0x0000000141F66BA0
extern Deletable_00000001411D92D0* g_0000000141E0FC60;   // 0x0000000141E0FC60
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayerOptions_reflection_;   // 0x0000000141F66B90
extern Deletable_00000001411D92D0* g_0000000141E0FC58;   // 0x0000000141E0FC58
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClearRecentPlayersOptions_reflection_;   // 0x0000000141F66B68
extern Deletable_00000001411D92D0* g_0000000141E0FC78;   // 0x0000000141E0FC78
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayerRemovedAssignment_reflection_;   // 0x0000000141F66B50
extern Deletable_00000001411D92D0* g_0000000141E0FC68;   // 0x0000000141E0FC68
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayer_reflection_;   // 0x0000000141F66B78
extern Deletable_00000001411D92D0* g_0000000141E0FC70;   // 0x0000000141E0FC70
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersState_reflection_;   // 0x0000000141F66BA8

// 0x00000001411D92D0
void sub_00000001411D92D0()
{
    delete g_0000000141E0FC80;
    delete ((Deletable_00000001411D92D0*)AddRecentPlayersOptions_reflection_);
    delete g_0000000141E0FC60;
    delete ((Deletable_00000001411D92D0*)RecentPlayerOptions_reflection_);
    delete g_0000000141E0FC58;
    delete ((Deletable_00000001411D92D0*)ClearRecentPlayersOptions_reflection_);
    delete g_0000000141E0FC78;
    delete ((Deletable_00000001411D92D0*)RecentPlayerRemovedAssignment_reflection_);
    delete g_0000000141E0FC68;
    delete ((Deletable_00000001411D92D0*)RecentPlayer_reflection_);
    delete g_0000000141E0FC70;
    delete ((Deletable_00000001411D92D0*)RecentPlayersState_reflection_);
}
