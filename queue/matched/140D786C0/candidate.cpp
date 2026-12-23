// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D786C0
{
    virtual ~Deletable_0000000140D786C0();
};

extern Deletable_0000000140D786C0* QuestRewardUpdate_default_instance_;   // 0x0000000141DEB8F0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_reflection_;   // 0x0000000141F64DD0
extern Deletable_0000000140D786C0* g_0000000141DEB8E8;   // 0x0000000141DEB8E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestRewardUpdate_QuestRewardDetails_reflection_;   // 0x0000000141F64DB8

// 0x0000000140D786C0
void sub_0000000140D786C0()
{
    delete QuestRewardUpdate_default_instance_;
    delete ((Deletable_0000000140D786C0*)QuestRewardUpdate_reflection_);
    delete g_0000000141DEB8E8;
    delete ((Deletable_0000000140D786C0*)QuestRewardUpdate_QuestRewardDetails_reflection_);
}
