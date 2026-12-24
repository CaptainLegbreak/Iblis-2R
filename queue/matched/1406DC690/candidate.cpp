class Object_00000001406DC690
{
public:
    virtual ~Object_00000001406DC690();
};
extern Object_00000001406DC690* GlobalGameCreationSettings_default_instance_;   // 0x0000000141CEDC50
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* GlobalGameCreationSettings_reflection_;   // 0x0000000141E092B0

// 0x00000001406DC690
void sub_00000001406DC690()
{
    delete GlobalGameCreationSettings_default_instance_;
    delete ((Object_00000001406DC690*)GlobalGameCreationSettings_reflection_);
}
