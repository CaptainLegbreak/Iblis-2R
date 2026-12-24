// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_00000001406BBC90_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_00000001406BBC90_Object* LoadingScreenUpdated_default_instance_;   // 0x0000000141CEDB90
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LoadingScreenUpdated_reflection_;   // 0x0000000141E09098

// 0x00000001406BBC90
void sub_00000001406BBC90()
{
    if (LoadingScreenUpdated_default_instance_)
        LoadingScreenUpdated_default_instance_->Destroy(1);
    sub_00000001406BBC90_Object* pObject = (sub_00000001406BBC90_Object*)((void*)LoadingScreenUpdated_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
