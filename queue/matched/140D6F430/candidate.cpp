struct Object_140D6F430
{
    virtual ~Object_140D6F430();
};

extern Object_140D6F430* ItemIdentified_default_instance_;   // 0x0000000141DEB8B0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemIdentified_reflection_;   // 0x0000000141F64D20

// 0x0000000140D6F430
void sub_0000000140D6F430()
{
    delete ItemIdentified_default_instance_;
    delete (Object_140D6F430*)((void*)ItemIdentified_reflection_);
}
