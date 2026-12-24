// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141140B10
{
    virtual ~Deletable_0000000141140B10();
};

extern Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityId_reflection_;   // 0x0000000141E776E8
extern void* Identity_default_instance_;   // 0x0000000141D20950
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141E77708

// 0x0000000141140B10
void sub_0000000141140B10()
{
    delete g_0000000141D20958;
    delete ((Deletable_0000000141140B10*)EntityId_reflection_);
    delete ((Deletable_0000000141140B10*)Identity_default_instance_);
    delete ((Deletable_0000000141140B10*)Identity_reflection_);
}
