// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_140757220
{
    virtual ~Deletable_140757220();
};
extern void* g_0000000141DDCEA8;   // 0x0000000141DDCEA8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameplaySettings_reflection_;   // 0x0000000141EF8600

// 0x0000000140757220
void sub_0000000140757220()
{
    delete static_cast<Deletable_140757220*>(g_0000000141DDCEA8);
    delete static_cast<Deletable_140757220*>((void*)GameplaySettings_reflection_);
}
