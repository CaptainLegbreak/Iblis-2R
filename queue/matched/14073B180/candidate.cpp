// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014073B180_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014073B180_Object* ItemRepaired_default_instance_;   // 0x0000000141DDCDF8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemRepaired_reflection_;   // 0x0000000141EF8400

// 0x000000014073B180
void sub_000000014073B180()
{
    if (ItemRepaired_default_instance_)
        ItemRepaired_default_instance_->Destroy(1);
    sub_000000014073B180_Object* pObject = (sub_000000014073B180_Object*)((void*)ItemRepaired_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
