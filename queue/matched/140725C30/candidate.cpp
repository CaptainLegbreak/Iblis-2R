// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140725C30
{
    virtual ~Deletable_0000000140725C30();
};

extern Deletable_0000000140725C30* ActUpdated_default_instance_;   // 0x0000000141DDCD80
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_reflection_;   // 0x0000000141EF82B0
extern Deletable_0000000140725C30* g_0000000141DDCD78;   // 0x0000000141DDCD78
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_ActSessionDetails_reflection_;   // 0x0000000141EF82B8

// 0x0000000140725C30
void sub_0000000140725C30()
{
    delete ActUpdated_default_instance_;
    delete ((Deletable_0000000140725C30*)ActUpdated_reflection_);
    delete g_0000000141DDCD78;
    delete ((Deletable_0000000140725C30*)ActUpdated_ActSessionDetails_reflection_);
}
