// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140CE1240_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140CE1240_Object* ItemImbued_default_instance_;   // 0x0000000141CFC630
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemImbued_reflection_;   // 0x0000000141E759C0

// 0x0000000140CE1240
void sub_0000000140CE1240()
{
    if (ItemImbued_default_instance_)
        ItemImbued_default_instance_->Destroy(1);
    sub_0000000140CE1240_Object* pObject = (sub_0000000140CE1240_Object*)((void*)ItemImbued_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
