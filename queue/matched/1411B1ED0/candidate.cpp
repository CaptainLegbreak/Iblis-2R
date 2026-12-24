// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411B1ED0
{
    virtual ~Deletable_00000001411B1ED0();
};

extern Deletable_00000001411B1ED0* g_0000000141D20E00;   // 0x0000000141D20E00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelPrivilegeSet_reflection_;   // 0x0000000141E780E0
extern Deletable_00000001411B1ED0* ChannelRole_default_instance_;   // 0x0000000141D20DF0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelRole_reflection_;   // 0x0000000141E780D8
extern Deletable_00000001411B1ED0* g_0000000141D20DF8;   // 0x0000000141D20DF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelRoleSet_reflection_;   // 0x0000000141E780F0

// 0x00000001411B1ED0
void sub_00000001411B1ED0()
{
    delete g_0000000141D20E00;
    delete ((Deletable_00000001411B1ED0*)ChannelPrivilegeSet_reflection_);
    delete ChannelRole_default_instance_;
    delete ((Deletable_00000001411B1ED0*)ChannelRole_reflection_);
    delete g_0000000141D20DF8;
    delete ((Deletable_00000001411B1ED0*)ChannelRoleSet_reflection_);
}
