// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014072F5E0
{
    virtual ~Deletable_000000014072F5E0();
};

extern Deletable_000000014072F5E0* PlayerDied_default_instance_;   // 0x0000000141DDCDB8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerDied_reflection_;   // 0x0000000141EF8350
extern Deletable_000000014072F5E0* g_0000000141DDCDC0;   // 0x0000000141DDCDC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerDied_PlayerDeathDetails_reflection_;   // 0x0000000141EF8340

// 0x000000014072F5E0
void sub_000000014072F5E0()
{
    delete PlayerDied_default_instance_;
    delete ((Deletable_000000014072F5E0*)PlayerDied_reflection_);
    delete g_0000000141DDCDC0;
    delete ((Deletable_000000014072F5E0*)PlayerDied_PlayerDeathDetails_reflection_);
}
