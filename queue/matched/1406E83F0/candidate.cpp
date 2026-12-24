// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1406E83F0
{
    virtual ~Deletable_1406E83F0();
};
extern void* StatEntry_default_instance_;   // 0x0000000141CEDCA0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* StatEntry_reflection_;   // 0x0000000141E093A8

// 0x00000001406E83F0
void sub_00000001406E83F0()
{
    delete static_cast<Deletable_1406E83F0*>(StatEntry_default_instance_);
    delete static_cast<Deletable_1406E83F0*>((void*)StatEntry_reflection_);
}
