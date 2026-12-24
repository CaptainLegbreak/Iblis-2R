// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406C6A90_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406C6A90_Object* ItemTransmogrified_default_instance_;   // 0x0000000141CEDBC8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemTransmogrified_reflection_;   // 0x0000000141E09140

// 0x00000001406C6A90
void sub_00000001406C6A90()
{
    if (ItemTransmogrified_default_instance_)
        ItemTransmogrified_default_instance_->Destroy(1);
    sub_00000001406C6A90_Object* pObject = (sub_00000001406C6A90_Object*)((void*)ItemTransmogrified_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
