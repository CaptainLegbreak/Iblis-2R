// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140D71550
{
    virtual ~Deletable_0000000140D71550();
};

extern Deletable_0000000140D71550* SkillPointUsed_default_instance_;   // 0x0000000141DEB8C0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_reflection_;   // 0x0000000141F64D60
extern void* SkillPointUsed_SkillUpdateDetails_default_instance_;   // 0x0000000141DEB8C8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_SkillUpdateDetails_reflection_;   // 0x0000000141F64D48

// 0x0000000140D71550
void sub_0000000140D71550()
{
    delete SkillPointUsed_default_instance_;
    delete ((Deletable_0000000140D71550*)SkillPointUsed_reflection_);
    delete ((Deletable_0000000140D71550*)SkillPointUsed_SkillUpdateDetails_default_instance_);
    delete ((Deletable_0000000140D71550*)SkillPointUsed_SkillUpdateDetails_reflection_);
}
