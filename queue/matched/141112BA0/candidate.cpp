// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141112BA0
{
    virtual ~Deletable_0000000141112BA0();
};

extern Deletable_0000000141112BA0* Variant_default_instance_;   // 0x0000000141D20760
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* Variant_reflection_;   // 0x0000000141E772E0
extern Deletable_0000000141112BA0* Attribute_default_instance_;   // 0x0000000141D20768
extern const ::google::protobuf::internal::GeneratedMessageReflection* Attribute_reflection_;   // 0x0000000141E772D0
extern Deletable_0000000141112BA0* g_0000000141D20758;   // 0x0000000141D20758
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeFilter_reflection_;   // 0x0000000141E772C8

// 0x0000000141112BA0
void sub_0000000141112BA0()
{
    delete Variant_default_instance_;
    delete ((Deletable_0000000141112BA0*)Variant_reflection_);
    delete Attribute_default_instance_;
    delete ((Deletable_0000000141112BA0*)Attribute_reflection_);
    delete g_0000000141D20758;
    delete ((Deletable_0000000141112BA0*)AttributeFilter_reflection_);
}
