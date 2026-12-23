// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D6C4F0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D6C4F0_Object* CharacterCreated_default_instance_;   // 0x0000000141DEB898
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterCreated_reflection_;   // 0x0000000141F64CC8

// 0x0000000140D6C4F0
void sub_0000000140D6C4F0()
{
    if (CharacterCreated_default_instance_)
        CharacterCreated_default_instance_->Destroy(1);
    sub_0000000140D6C4F0_Object* pObject = (sub_0000000140D6C4F0_Object*)((void*)CharacterCreated_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
