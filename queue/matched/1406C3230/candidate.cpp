// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406C3230_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406C3230_Object* ItemDetails_default_instance_;   // 0x0000000141CEDBC0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemDetails_reflection_;   // 0x0000000141E09128

// 0x00000001406C3230
void sub_00000001406C3230()
{
    if (ItemDetails_default_instance_)
        ItemDetails_default_instance_->Destroy(1);
    sub_00000001406C3230_Object* pObject = (sub_00000001406C3230_Object*)((void*)ItemDetails_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
