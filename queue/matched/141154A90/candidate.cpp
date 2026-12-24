// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141154A90
{
    virtual ~Deletable_0000000141154A90();
};

extern Deletable_0000000141154A90* g_0000000141D20A50;   // 0x0000000141D20A50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AddRecentPlayersOptions_reflection_;   // 0x0000000141E77930
extern Deletable_0000000141154A90* g_0000000141D20A30;   // 0x0000000141D20A30
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayerOptions_reflection_;   // 0x0000000141E77920
extern Deletable_0000000141154A90* g_0000000141D20A58;   // 0x0000000141D20A58
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClearRecentPlayersOptions_reflection_;   // 0x0000000141E778F8
extern Deletable_0000000141154A90* g_0000000141D20A48;   // 0x0000000141D20A48
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayerRemovedAssignment_reflection_;   // 0x0000000141E778E0
extern Deletable_0000000141154A90* g_0000000141D20A40;   // 0x0000000141D20A40
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayer_reflection_;   // 0x0000000141E77908
extern Deletable_0000000141154A90* g_0000000141D20A38;   // 0x0000000141D20A38
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersState_reflection_;   // 0x0000000141E77938

// 0x0000000141154A90
void sub_0000000141154A90()
{
    delete g_0000000141D20A50;
    delete ((Deletable_0000000141154A90*)AddRecentPlayersOptions_reflection_);
    delete g_0000000141D20A30;
    delete ((Deletable_0000000141154A90*)RecentPlayerOptions_reflection_);
    delete g_0000000141D20A58;
    delete ((Deletable_0000000141154A90*)ClearRecentPlayersOptions_reflection_);
    delete g_0000000141D20A48;
    delete ((Deletable_0000000141154A90*)RecentPlayerRemovedAssignment_reflection_);
    delete g_0000000141D20A40;
    delete ((Deletable_0000000141154A90*)RecentPlayer_reflection_);
    delete g_0000000141D20A38;
    delete ((Deletable_0000000141154A90*)RecentPlayersState_reflection_);
}
