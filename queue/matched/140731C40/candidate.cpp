// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140731C40_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140731C40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141DDCDC8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemChronicleAdded_reflection_;   // 0x0000000141EF8378

// 0x0000000140731C40
void sub_0000000140731C40()
{
    if (ItemChronicleAdded_default_instance_)
        ItemChronicleAdded_default_instance_->Destroy(1);
    sub_0000000140731C40_Object* pObject = (sub_0000000140731C40_Object*)((void*)ItemChronicleAdded_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
