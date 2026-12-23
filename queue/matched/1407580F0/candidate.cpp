// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1407580F0
{
    virtual ~Deletable_1407580F0();
};
extern void* StatEntry_default_instance_;   // 0x0000000141DDCEB0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* StatEntry_reflection_;   // 0x0000000141EF8610

// 0x00000001407580F0
void sub_00000001407580F0()
{
    delete static_cast<Deletable_1407580F0*>(StatEntry_default_instance_);
    delete static_cast<Deletable_1407580F0*>((void*)StatEntry_reflection_);
}
