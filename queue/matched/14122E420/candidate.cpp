// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014122E420
{
    virtual ~Deletable_000000014122E420();
};

extern Deletable_000000014122E420* g_0000000141D212C8;   // 0x0000000141D212C8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Role_reflection_;   // 0x0000000141E78B78
extern Deletable_000000014122E420* RoleState_default_instance_;   // 0x0000000141D212C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleState_reflection_;   // 0x0000000141E78B68

// 0x000000014122E420
void sub_000000014122E420()
{
    delete g_0000000141D212C8;
    delete ((Deletable_000000014122E420*)Role_reflection_);
    delete RoleState_default_instance_;
    delete ((Deletable_000000014122E420*)RoleState_reflection_);
}
