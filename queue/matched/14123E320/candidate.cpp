// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014123E320
{
    virtual ~Deletable_000000014123E320();
};

extern Deletable_000000014123E320* g_0000000141D21360;   // 0x0000000141D21360
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UnsignedIntRange_reflection_;   // 0x0000000141E78CA0
extern Deletable_000000014123E320* g_0000000141D21358;   // 0x0000000141D21358
extern const ::google::protobuf::internal::GeneratedMessageReflection* SignedIntRange_reflection_;   // 0x0000000141E78CB8
extern Deletable_000000014123E320* g_0000000141D21368;   // 0x0000000141D21368
extern const ::google::protobuf::internal::GeneratedMessageReflection* FloatRange_reflection_;   // 0x0000000141E78C90

// 0x000000014123E320
void sub_000000014123E320()
{
    delete g_0000000141D21360;
    delete ((Deletable_000000014123E320*)UnsignedIntRange_reflection_);
    delete g_0000000141D21358;
    delete ((Deletable_000000014123E320*)SignedIntRange_reflection_);
    delete g_0000000141D21368;
    delete ((Deletable_000000014123E320*)FloatRange_reflection_);
}
