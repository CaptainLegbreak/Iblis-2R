// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406C1F40_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406C1F40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141CEDBB8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemChronicleAdded_reflection_;   // 0x0000000141E09110

// 0x00000001406C1F40
void sub_00000001406C1F40()
{
    if (ItemChronicleAdded_default_instance_)
        ItemChronicleAdded_default_instance_->Destroy(1);
    sub_00000001406C1F40_Object* pObject = (sub_00000001406C1F40_Object*)((void*)ItemChronicleAdded_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
