// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014123CFE0
{
    virtual ~Deletable_000000014123CFE0();
};

extern Deletable_000000014123CFE0* g_0000000141D21350;   // 0x0000000141D21350
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChallengeExternalRequest_reflection_;   // 0x0000000141E78C80
extern Deletable_000000014123CFE0* g_0000000141D21348;   // 0x0000000141D21348
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChallengeExternalResult_reflection_;   // 0x0000000141E78C68

// 0x000000014123CFE0
void sub_000000014123CFE0()
{
    delete g_0000000141D21350;
    delete ((Deletable_000000014123CFE0*)ChallengeExternalRequest_reflection_);
    delete g_0000000141D21348;
    delete ((Deletable_000000014123CFE0*)ChallengeExternalResult_reflection_);
}
