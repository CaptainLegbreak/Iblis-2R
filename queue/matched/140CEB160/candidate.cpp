struct Object_140CEB160
{
    virtual ~Object_140CEB160();
};

extern Object_140CEB160* ItemIdentified_default_instance_;   // 0x0000000141CFC680
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemIdentified_reflection_;   // 0x0000000141E75AB0

// 0x0000000140CEB160
void sub_0000000140CEB160()
{
    delete ItemIdentified_default_instance_;
    delete (Object_140CEB160*)((void*)ItemIdentified_reflection_);
}
