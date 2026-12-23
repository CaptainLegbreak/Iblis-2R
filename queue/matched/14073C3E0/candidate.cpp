// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014073C3E0_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014073C3E0_Object* ItemSold_default_instance_;   // 0x0000000141DDCE00
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemSold_reflection_;   // 0x0000000141EF8418

// 0x000000014073C3E0
void sub_000000014073C3E0()
{
    if (ItemSold_default_instance_)
        ItemSold_default_instance_->Destroy(1);
    sub_000000014073C3E0_Object* pObject = (sub_000000014073C3E0_Object*)((void*)ItemSold_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
