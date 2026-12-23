// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140732F30_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140732F30_Object* ItemDetails_default_instance_;   // 0x0000000141DDCDD0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemDetails_reflection_;   // 0x0000000141EF8390

// 0x0000000140732F30
void sub_0000000140732F30()
{
    if (ItemDetails_default_instance_)
        ItemDetails_default_instance_->Destroy(1);
    sub_0000000140732F30_Object* pObject = (sub_0000000140732F30_Object*)((void*)ItemDetails_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
