// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406B2620
{
    virtual ~Deletable_00000001406B2620();
};

extern Deletable_00000001406B2620* QuestUpdate_default_instance_;   // 0x0000000141CEDB60
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestUpdate_reflection_;   // 0x0000000141E09018
extern Deletable_00000001406B2620* g_0000000141CEDB58;   // 0x0000000141CEDB58
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestUpdate_QuestProgressDetails_reflection_;   // 0x0000000141E09020

// 0x00000001406B2620
void sub_00000001406B2620()
{
    delete QuestUpdate_default_instance_;
    delete ((Deletable_00000001406B2620*)QuestUpdate_reflection_);
    delete g_0000000141CEDB58;
    delete ((Deletable_00000001406B2620*)QuestUpdate_QuestProgressDetails_reflection_);
}
