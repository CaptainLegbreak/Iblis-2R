struct Object_140CEC0C0
{
    virtual ~Object_140CEC0C0();
};

extern Object_140CEC0C0* ItemSocketed_default_instance_;   // 0x0000000141CFC688
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemSocketed_reflection_;   // 0x0000000141E75AB8

// 0x0000000140CEC0C0
void sub_0000000140CEC0C0()
{
    delete ItemSocketed_default_instance_;
    delete (Object_140CEC0C0*)((void*)ItemSocketed_reflection_);
}
