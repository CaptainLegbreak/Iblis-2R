// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140737ED0
{
    virtual ~Deletable_0000000140737ED0();
};

extern Deletable_0000000140737ED0* KeybindingsUpdated_default_instance_;   // 0x0000000141DDCDE0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_reflection_;   // 0x0000000141EF83B0
extern Deletable_0000000140737ED0* g_0000000141DDCDE8;   // 0x0000000141DDCDE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_KeybindingCommand_reflection_;   // 0x0000000141EF83C8

// 0x0000000140737ED0
void sub_0000000140737ED0()
{
    delete KeybindingsUpdated_default_instance_;
    delete ((Deletable_0000000140737ED0*)KeybindingsUpdated_reflection_);
    delete g_0000000141DDCDE8;
    delete ((Deletable_0000000140737ED0*)KeybindingsUpdated_KeybindingCommand_reflection_);
}
