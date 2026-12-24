// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1406E52D0
{
    virtual ~Deletable_1406E52D0();
};
extern void* g_0000000141CEDC88;   // 0x0000000141CEDC88
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* AccessibilitySettings_reflection_;   // 0x0000000141E09358

// 0x00000001406E52D0
void sub_00000001406E52D0()
{
    delete static_cast<Deletable_1406E52D0*>(g_0000000141CEDC88);
    delete static_cast<Deletable_1406E52D0*>((void*)AccessibilitySettings_reflection_);
}
