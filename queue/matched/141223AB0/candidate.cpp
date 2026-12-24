// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141223AB0
{
    virtual ~Deletable_0000000141223AB0();
};

extern Deletable_0000000141223AB0* EmbedImage_default_instance_;   // 0x0000000141D21288
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedImage_reflection_;   // 0x0000000141E78AD8
extern Deletable_0000000141223AB0* Provider_default_instance_;   // 0x0000000141D21278
extern const ::google::protobuf::internal::GeneratedMessageReflection* Provider_reflection_;   // 0x0000000141E78AD0
extern Deletable_0000000141223AB0* EmbedHTML_default_instance_;   // 0x0000000141D21290
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedHTML_reflection_;   // 0x0000000141E78AB8
extern Deletable_0000000141223AB0* EmbedInfo_default_instance_;   // 0x0000000141D21280
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedInfo_reflection_;   // 0x0000000141E78AE0

// 0x0000000141223AB0
void sub_0000000141223AB0()
{
    delete EmbedImage_default_instance_;
    delete ((Deletable_0000000141223AB0*)EmbedImage_reflection_);
    delete Provider_default_instance_;
    delete ((Deletable_0000000141223AB0*)Provider_reflection_);
    delete EmbedHTML_default_instance_;
    delete ((Deletable_0000000141223AB0*)EmbedHTML_reflection_);
    delete EmbedInfo_default_instance_;
    delete ((Deletable_0000000141223AB0*)EmbedInfo_reflection_);
}
