struct Object_140CE92A0
{
    virtual ~Object_140CE92A0();
};

extern Object_140CE92A0* ItemDropped_default_instance_;   // 0x0000000141CFC670
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemDropped_reflection_;   // 0x0000000141E75A70

// 0x0000000140CE92A0
void sub_0000000140CE92A0()
{
    delete ItemDropped_default_instance_;
    delete (Object_140CE92A0*)((void*)ItemDropped_reflection_);
}
