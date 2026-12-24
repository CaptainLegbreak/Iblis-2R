// Deletes the two objects held in a pair of globals through their virtual destructors.
struct Deletable_1406E7520
{
    virtual ~Deletable_1406E7520();
};
extern void* g_0000000141CEDC98;   // 0x0000000141CEDC98
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameplaySettings_reflection_;   // 0x0000000141E09398

// 0x00000001406E7520
void sub_00000001406E7520()
{
    delete static_cast<Deletable_1406E7520*>(g_0000000141CEDC98);
    delete static_cast<Deletable_1406E7520*>((void*)GameplaySettings_reflection_);
}
