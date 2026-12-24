struct Object_140CEA200
{
    virtual ~Object_140CEA200();
};

extern Object_140CEA200* ItemMoved_default_instance_;   // 0x0000000141CFC678
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemMoved_reflection_;   // 0x0000000141E75A98

// 0x0000000140CEA200
void sub_0000000140CEA200()
{
    delete ItemMoved_default_instance_;
    delete (Object_140CEA200*)((void*)ItemMoved_reflection_);
}
