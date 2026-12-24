// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140CF43F0
{
    virtual ~Deletable_0000000140CF43F0();
};

extern Deletable_0000000140CF43F0* QuestRewardUpdate_default_instance_;   // 0x0000000141CFC6C0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_reflection_;   // 0x0000000141E75B60
extern Deletable_0000000140CF43F0* g_0000000141CFC6B8;   // 0x0000000141CFC6B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_QuestRewardDetails_reflection_;   // 0x0000000141E75B48

// 0x0000000140CF43F0
void sub_0000000140CF43F0()
{
    delete QuestRewardUpdate_default_instance_;
    delete ((Deletable_0000000140CF43F0*)QuestRewardUpdate_reflection_);
    delete g_0000000141CFC6B8;
    delete ((Deletable_0000000140CF43F0*)QuestRewardUpdate_QuestRewardDetails_reflection_);
}
