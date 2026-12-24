struct Object_140CF0480
{
    virtual ~Object_140CF0480();
};

extern Object_140CF0480* LevelLandmarkReached_default_instance_;   // 0x0000000141CFC6A8
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* LevelLandmarkReached_reflection_;   // 0x0000000141E75B20

// 0x0000000140CF0480
void sub_0000000140CF0480()
{
    delete LevelLandmarkReached_default_instance_;
    delete (Object_140CF0480*)((void*)LevelLandmarkReached_reflection_);
}
