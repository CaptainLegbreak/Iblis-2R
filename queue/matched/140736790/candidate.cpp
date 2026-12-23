// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_0000000140736790_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_0000000140736790_Object* ItemTransmogrified_default_instance_;   // 0x0000000141DDCDD8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemTransmogrified_reflection_;   // 0x0000000141EF83A8

// 0x0000000140736790
void sub_0000000140736790()
{
    if (ItemTransmogrified_default_instance_)
        ItemTransmogrified_default_instance_->Destroy(1);
    sub_0000000140736790_Object* pObject = (sub_0000000140736790_Object*)((void*)ItemTransmogrified_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
