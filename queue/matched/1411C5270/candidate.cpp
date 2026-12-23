// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411C5270
{
    virtual ~Deletable_00000001411C5270();
};

extern Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* EntityId_reflection_;   // 0x0000000141F66958
extern void* Identity_default_instance_;   // 0x0000000141E0FB78
extern const ::google::protobuf::internal::GeneratedMessageReflection* Identity_reflection_;   // 0x0000000141F66978

// 0x00000001411C5270
void sub_00000001411C5270()
{
    delete g_0000000141E0FB80;
    delete ((Deletable_00000001411C5270*)EntityId_reflection_);
    delete ((Deletable_00000001411C5270*)Identity_default_instance_);
    delete ((Deletable_00000001411C5270*)Identity_reflection_);
}
