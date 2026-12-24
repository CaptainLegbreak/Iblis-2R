// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406BD260
{
    virtual ~Deletable_00000001406BD260();
};

extern Deletable_00000001406BD260* BossKilled_default_instance_;   // 0x0000000141CEDB98
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* BossKilled_reflection_;   // 0x0000000141E090C0
extern Deletable_00000001406BD260* BossKilled_BossDetails_default_instance_;   // 0x0000000141CEDBA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* BossKilled_BossDetails_reflection_;   // 0x0000000141E090C8

// 0x00000001406BD260
void sub_00000001406BD260()
{
    delete BossKilled_default_instance_;
    delete ((Deletable_00000001406BD260*)BossKilled_reflection_);
    delete BossKilled_BossDetails_default_instance_;
    delete ((Deletable_00000001406BD260*)BossKilled_BossDetails_reflection_);
}
