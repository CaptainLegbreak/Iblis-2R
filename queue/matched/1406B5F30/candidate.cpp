// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406B5F30
{
    virtual ~Deletable_00000001406B5F30();
};

extern Deletable_00000001406B5F30* ActUpdated_default_instance_;   // 0x0000000141CEDB68
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_reflection_;   // 0x0000000141E09048
extern Deletable_00000001406B5F30* g_0000000141CEDB70;   // 0x0000000141CEDB70
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_ActSessionDetails_reflection_;   // 0x0000000141E09050

// 0x00000001406B5F30
void sub_00000001406B5F30()
{
    delete ActUpdated_default_instance_;
    delete ((Deletable_00000001406B5F30*)ActUpdated_reflection_);
    delete g_0000000141CEDB70;
    delete ((Deletable_00000001406B5F30*)ActUpdated_ActSessionDetails_reflection_);
}
