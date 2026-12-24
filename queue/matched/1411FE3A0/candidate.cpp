// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411FE3A0
{
    virtual ~Deletable_00000001411FE3A0();
};

extern Deletable_00000001411FE3A0* g_0000000141D21110;   // 0x0000000141D21110
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilter_reflection_;   // 0x0000000141E787B0
extern Deletable_00000001411FE3A0* g_0000000141D21118;   // 0x0000000141D21118
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilters_reflection_;   // 0x0000000141E787A8

// 0x00000001411FE3A0
void sub_00000001411FE3A0()
{
    delete g_0000000141D21110;
    delete ((Deletable_00000001411FE3A0*)WordFilter_reflection_);
    delete g_0000000141D21118;
    delete ((Deletable_00000001411FE3A0*)WordFilters_reflection_);
}
