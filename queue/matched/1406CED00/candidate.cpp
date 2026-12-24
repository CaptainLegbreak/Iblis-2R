// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406CED00
{
    virtual ~Deletable_00000001406CED00();
};

extern Deletable_00000001406CED00* Level_default_instance_;   // 0x0000000141CEDC00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Level_reflection_;   // 0x0000000141E091E0
extern Deletable_00000001406CED00* GameContext_default_instance_;   // 0x0000000141CEDC08
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameContext_reflection_;   // 0x0000000141E091E8

// 0x00000001406CED00
void sub_00000001406CED00()
{
    delete Level_default_instance_;
    delete ((Deletable_00000001406CED00*)Level_reflection_);
    delete GameContext_default_instance_;
    delete ((Deletable_00000001406CED00*)GameContext_reflection_);
}
