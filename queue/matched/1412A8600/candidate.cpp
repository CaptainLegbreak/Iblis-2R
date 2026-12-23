// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412A8600
{
    virtual ~Deletable_00000001412A8600();
};

extern Deletable_00000001412A8600* EmbedImage_default_instance_;   // 0x0000000141E104B0
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedImage_reflection_;   // 0x0000000141F67D48
extern Deletable_00000001412A8600* Provider_default_instance_;   // 0x0000000141E104A8
extern const ::google::protobuf::internal::GeneratedMessageReflection* Provider_reflection_;   // 0x0000000141F67D40
extern Deletable_00000001412A8600* EmbedHTML_default_instance_;   // 0x0000000141E104B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedHTML_reflection_;   // 0x0000000141F67D28
extern Deletable_00000001412A8600* EmbedInfo_default_instance_;   // 0x0000000141E104A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* EmbedInfo_reflection_;   // 0x0000000141F67D50

// 0x00000001412A8600
void sub_00000001412A8600()
{
    delete EmbedImage_default_instance_;
    delete ((Deletable_00000001412A8600*)EmbedImage_reflection_);
    delete Provider_default_instance_;
    delete ((Deletable_00000001412A8600*)Provider_reflection_);
    delete EmbedHTML_default_instance_;
    delete ((Deletable_00000001412A8600*)EmbedHTML_reflection_);
    delete EmbedInfo_default_instance_;
    delete ((Deletable_00000001412A8600*)EmbedInfo_reflection_);
}
