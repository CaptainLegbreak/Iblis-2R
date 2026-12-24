// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406EDBC0
{
    virtual ~Deletable_00000001406EDBC0();
};

extern Deletable_00000001406EDBC0* g_0000000141CEDCC8;   // 0x0000000141CEDCC8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueBonusState_reflection_;   // 0x0000000141E09420
extern Deletable_00000001406EDBC0* AttackerState_default_instance_;   // 0x0000000141CEDCD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttackerState_reflection_;   // 0x0000000141E09408

// 0x00000001406EDBC0
void sub_00000001406EDBC0()
{
    delete g_0000000141CEDCC8;
    delete ((Deletable_00000001406EDBC0*)UniqueBonusState_reflection_);
    delete AttackerState_default_instance_;
    delete ((Deletable_00000001406EDBC0*)AttackerState_reflection_);
}
