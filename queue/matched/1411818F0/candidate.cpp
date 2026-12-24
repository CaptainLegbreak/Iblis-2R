// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001411818F0
{
    virtual ~Deletable_00000001411818F0();
};

extern Deletable_00000001411818F0* Score_default_instance_;   // 0x0000000141D20C28
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Score_reflection_;   // 0x0000000141E77D00
extern Deletable_00000001411818F0* Rank_default_instance_;   // 0x0000000141D20C20
extern const ::google::protobuf::internal::GeneratedMessageReflection* Rank_reflection_;   // 0x0000000141E77CE8

// 0x00000001411818F0
void sub_00000001411818F0()
{
    delete Score_default_instance_;
    delete ((Deletable_00000001411818F0*)Score_reflection_);
    delete Rank_default_instance_;
    delete ((Deletable_00000001411818F0*)Rank_reflection_);
}
