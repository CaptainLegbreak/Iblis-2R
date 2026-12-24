// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406C81D0
{
    virtual ~Deletable_00000001406C81D0();
};

extern Deletable_00000001406C81D0* KeybindingsUpdated_default_instance_;   // 0x0000000141CEDBD8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_reflection_;   // 0x0000000141E09148
extern Deletable_00000001406C81D0* g_0000000141CEDBD0;   // 0x0000000141CEDBD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_KeybindingCommand_reflection_;   // 0x0000000141E09160

// 0x00000001406C81D0
void sub_00000001406C81D0()
{
    delete KeybindingsUpdated_default_instance_;
    delete ((Deletable_00000001406C81D0*)KeybindingsUpdated_reflection_);
    delete g_0000000141CEDBD0;
    delete ((Deletable_00000001406C81D0*)KeybindingsUpdated_KeybindingCommand_reflection_);
}
