// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_140754FD0
{
    virtual ~Deletable_140754FD0();
};
extern void* g_0000000141DDCE98;   // 0x0000000141DDCE98
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccessibilitySettings_reflection_;   // 0x0000000141EF85C0

// 0x0000000140754FD0
void sub_0000000140754FD0()
{
    delete static_cast<Deletable_140754FD0*>(g_0000000141DDCE98);
    delete static_cast<Deletable_140754FD0*>((void*)AccessibilitySettings_reflection_);
}
