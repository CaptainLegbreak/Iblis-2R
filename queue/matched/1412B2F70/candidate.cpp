// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412B2F70
{
    virtual ~Deletable_00000001412B2F70();
};

extern Deletable_00000001412B2F70* g_0000000141E104E8;   // 0x0000000141E104E8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Role_reflection_;   // 0x0000000141F67DE8
extern Deletable_00000001412B2F70* RoleState_default_instance_;   // 0x0000000141E104F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RoleState_reflection_;   // 0x0000000141F67DD8

// 0x00000001412B2F70
void sub_00000001412B2F70()
{
    delete g_0000000141E104E8;
    delete ((Deletable_00000001412B2F70*)Role_reflection_);
    delete RoleState_default_instance_;
    delete ((Deletable_00000001412B2F70*)RoleState_reflection_);
}
