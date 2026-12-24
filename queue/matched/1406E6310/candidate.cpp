// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1406E6310
{
    virtual ~Deletable_1406E6310();
};
extern void* GpuDetails_default_instance_;   // 0x0000000141CEDC90
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GpuDetails_reflection_;   // 0x0000000141E09378

// 0x00000001406E6310
void sub_00000001406E6310()
{
    delete static_cast<Deletable_1406E6310*>(GpuDetails_default_instance_);
    delete static_cast<Deletable_1406E6310*>((void*)GpuDetails_reflection_);
}
