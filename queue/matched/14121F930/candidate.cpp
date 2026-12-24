// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_000000014121F930
{
    virtual ~Deletable_000000014121F930();
};

extern Deletable_000000014121F930* Invitation_default_instance_;   // 0x0000000141D21260
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Invitation_reflection_;   // 0x0000000141E78A50
extern Deletable_000000014121F930* InvitationParams_default_instance_;   // 0x0000000141D21258
extern const ::google::protobuf::internal::GeneratedMessageReflection* InvitationParams_reflection_;   // 0x0000000141E78A70

// 0x000000014121F930
void sub_000000014121F930()
{
    delete Invitation_default_instance_;
    delete ((Deletable_000000014121F930*)Invitation_reflection_);
    delete InvitationParams_default_instance_;
    delete ((Deletable_000000014121F930*)InvitationParams_reflection_);
}
