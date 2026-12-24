// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000140CED280
{
    virtual ~Deletable_0000000140CED280();
};

extern Deletable_0000000140CED280* SkillPointUsed_default_instance_;   // 0x0000000141CFC698
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_reflection_;   // 0x0000000141E75AF0
extern void* SkillPointUsed_SkillUpdateDetails_default_instance_;   // 0x0000000141CFC690
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_SkillUpdateDetails_reflection_;   // 0x0000000141E75AD8

// 0x0000000140CED280
void sub_0000000140CED280()
{
    delete SkillPointUsed_default_instance_;
    delete ((Deletable_0000000140CED280*)SkillPointUsed_reflection_);
    delete ((Deletable_0000000140CED280*)SkillPointUsed_SkillUpdateDetails_default_instance_);
    delete ((Deletable_0000000140CED280*)SkillPointUsed_SkillUpdateDetails_reflection_);
}
