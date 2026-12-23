// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140D66610_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140D66610_Object* ItemConsumed_default_instance_;   // 0x0000000141DEB868
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemConsumed_reflection_;   // 0x0000000141F64C48

// 0x0000000140D66610
void sub_0000000140D66610()
{
    if (ItemConsumed_default_instance_)
        ItemConsumed_default_instance_->Destroy(1);
    sub_0000000140D66610_Object* pObject = (sub_0000000140D66610_Object*)((void*)ItemConsumed_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
