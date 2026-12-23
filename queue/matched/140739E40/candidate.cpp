// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140739E40_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140739E40_Object* ItemBought_default_instance_;   // 0x0000000141DDCDF0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemBought_reflection_;   // 0x0000000141EF83D8

// 0x0000000140739E40
void sub_0000000140739E40()
{
    if (ItemBought_default_instance_)
        ItemBought_default_instance_->Destroy(1);
    sub_0000000140739E40_Object* pObject = (sub_0000000140739E40_Object*)((void*)ItemBought_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
