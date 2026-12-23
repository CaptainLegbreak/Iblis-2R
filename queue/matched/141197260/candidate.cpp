// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141197260
{
    virtual ~Deletable_0000000141197260();
};

extern Deletable_0000000141197260* Variant_default_instance_;   // 0x0000000141E0F990
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Variant_reflection_;   // 0x0000000141F66550
extern Deletable_0000000141197260* Attribute_default_instance_;   // 0x0000000141E0F988
extern const ::google::protobuf::internal::GeneratedMessageReflection* Attribute_reflection_;   // 0x0000000141F66540
extern Deletable_0000000141197260* g_0000000141E0F980;   // 0x0000000141E0F980
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeFilter_reflection_;   // 0x0000000141F66538

// 0x0000000141197260
void sub_0000000141197260()
{
    delete Variant_default_instance_;
    delete ((Deletable_0000000141197260*)Variant_reflection_);
    delete Attribute_default_instance_;
    delete ((Deletable_0000000141197260*)Attribute_reflection_);
    delete g_0000000141E0F980;
    delete ((Deletable_0000000141197260*)AttributeFilter_reflection_);
}
