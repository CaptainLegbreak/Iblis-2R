// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_140756010
{
    virtual ~Deletable_140756010();
};
extern void* GpuDetails_default_instance_;   // 0x0000000141DDCEA0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GpuDetails_reflection_;   // 0x0000000141EF85E0

// 0x0000000140756010
void sub_0000000140756010()
{
    delete static_cast<Deletable_140756010*>(GpuDetails_default_instance_);
    delete static_cast<Deletable_140756010*>((void*)GpuDetails_reflection_);
}
