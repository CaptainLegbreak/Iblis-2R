// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140722320
{
    virtual ~Deletable_0000000140722320();
};

extern Deletable_0000000140722320* QuestUpdate_default_instance_;   // 0x0000000141DDCD68
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestUpdate_reflection_;   // 0x0000000141EF8280
extern Deletable_0000000140722320* g_0000000141DDCD70;   // 0x0000000141DDCD70
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestUpdate_QuestProgressDetails_reflection_;   // 0x0000000141EF8288

// 0x0000000140722320
void sub_0000000140722320()
{
    delete QuestUpdate_default_instance_;
    delete ((Deletable_0000000140722320*)QuestUpdate_reflection_);
    delete g_0000000141DDCD70;
    delete ((Deletable_0000000140722320*)QuestUpdate_QuestProgressDetails_reflection_);
}
