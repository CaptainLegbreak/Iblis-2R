// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001406E9570
{
    virtual ~Deletable_00000001406E9570();
};

extern Deletable_00000001406E9570* Skill_default_instance_;   // 0x0000000141CEDCB0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Skill_reflection_;   // 0x0000000141E093B8
extern Deletable_00000001406E9570* g_0000000141CEDCA8;   // 0x0000000141CEDCA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillState_reflection_;   // 0x0000000141E093C0

// 0x00000001406E9570
void sub_00000001406E9570()
{
    delete Skill_default_instance_;
    delete ((Deletable_00000001406E9570*)Skill_reflection_);
    delete g_0000000141CEDCA8;
    delete ((Deletable_00000001406E9570*)SkillState_reflection_);
}
