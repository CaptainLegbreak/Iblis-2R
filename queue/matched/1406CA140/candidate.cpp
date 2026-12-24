// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406CA140_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406CA140_Object* ItemBought_default_instance_;   // 0x0000000141CEDBE0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemBought_reflection_;   // 0x0000000141E09170

// 0x00000001406CA140
void sub_00000001406CA140()
{
    if (ItemBought_default_instance_)
        ItemBought_default_instance_->Destroy(1);
    sub_00000001406CA140_Object* pObject = (sub_00000001406CA140_Object*)((void*)ItemBought_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
