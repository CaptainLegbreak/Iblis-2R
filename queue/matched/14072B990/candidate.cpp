// Shutdown of a registered type: deletes its two global singletons through their virtual deleting destructors.
struct sub_000000014072B990_Object
{
    virtual void* Destroy(unsigned int nFlags);
};

extern sub_000000014072B990_Object* LoadingScreenUpdated_default_instance_;   // 0x0000000141DDCDA0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LoadingScreenUpdated_reflection_;   // 0x0000000141EF8300

// 0x000000014072B990
void sub_000000014072B990()
{
    if (LoadingScreenUpdated_default_instance_)
        LoadingScreenUpdated_default_instance_->Destroy(1);
    sub_000000014072B990_Object* pObject = (sub_000000014072B990_Object*)((void*)LoadingScreenUpdated_reflection_);
    if (pObject)
        pObject->Destroy(1);
}
