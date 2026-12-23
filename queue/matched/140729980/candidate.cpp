// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140729980
{
    virtual ~Deletable_0000000140729980();
};

extern Deletable_0000000140729980* GameEnded_default_instance_;   // 0x0000000141DDCD90
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameEnded_reflection_;   // 0x0000000141EF82F0
extern Deletable_0000000140729980* g_0000000141DDCD98;   // 0x0000000141DDCD98
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameEnded_GameSessionDetails_reflection_;   // 0x0000000141EF82E8

// 0x0000000140729980
void sub_0000000140729980()
{
    delete GameEnded_default_instance_;
    delete ((Deletable_0000000140729980*)GameEnded_reflection_);
    delete g_0000000141DDCD98;
    delete ((Deletable_0000000140729980*)GameEnded_GameSessionDetails_reflection_);
}
