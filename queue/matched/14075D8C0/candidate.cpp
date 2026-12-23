// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014075D8C0
{
    virtual ~Deletable_000000014075D8C0();
};

extern Deletable_000000014075D8C0* g_0000000141DDCEE0;   // 0x0000000141DDCEE0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueBonusState_reflection_;   // 0x0000000141EF8688
extern Deletable_000000014075D8C0* AttackerState_default_instance_;   // 0x0000000141DDCED8
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttackerState_reflection_;   // 0x0000000141EF8670

// 0x000000014075D8C0
void sub_000000014075D8C0()
{
    delete g_0000000141DDCEE0;
    delete ((Deletable_000000014075D8C0*)UniqueBonusState_reflection_);
    delete AttackerState_default_instance_;
    delete ((Deletable_000000014075D8C0*)AttackerState_reflection_);
}
