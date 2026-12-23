// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D6B590_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D6B590_Object* ItemPickedUp_default_instance_;   // 0x0000000141DEB890
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemPickedUp_reflection_;   // 0x0000000141F64CC0

// 0x0000000140D6B590
void sub_0000000140D6B590()
{
    if (ItemPickedUp_default_instance_)
        ItemPickedUp_default_instance_->Destroy(1);
    sub_0000000140D6B590_Object* pObject = (sub_0000000140D6B590_Object*)((void*)ItemPickedUp_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
