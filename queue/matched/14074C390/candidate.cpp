class Object_000000014074C390
{
public:
    virtual ~Object_000000014074C390();
};
extern Object_000000014074C390* GlobalGameCreationSettings_default_instance_;   // 0x0000000141DDCE60
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GlobalGameCreationSettings_reflection_;   // 0x0000000141EF8518

// 0x000000014074C390
void sub_000000014074C390()
{
    delete GlobalGameCreationSettings_default_instance_;
    delete ((Object_000000014074C390*)GlobalGameCreationSettings_reflection_);
}
