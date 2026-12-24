// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406CB480_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406CB480_Object* ItemRepaired_default_instance_;   // 0x0000000141CEDBE8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemRepaired_reflection_;   // 0x0000000141E09198

// 0x00000001406CB480
void sub_00000001406CB480()
{
    if (ItemRepaired_default_instance_)
        ItemRepaired_default_instance_->Destroy(1);
    sub_00000001406CB480_Object* pObject = (sub_00000001406CB480_Object*)((void*)ItemRepaired_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
