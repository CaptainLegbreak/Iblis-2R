// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140CE23B0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140CE23B0_Object* ItemConsumed_default_instance_;   // 0x0000000141CFC638
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemConsumed_reflection_;   // 0x0000000141E759D8

// 0x0000000140CE23B0
void sub_0000000140CE23B0()
{
    if (ItemConsumed_default_instance_)
        ItemConsumed_default_instance_->Destroy(1);
    sub_0000000140CE23B0_Object* pObject = (sub_0000000140CE23B0_Object*)((void*)ItemConsumed_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
