struct Object_140CF0480;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140CF03A0();   // 0x0000000140CF03A0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_game_level_landmark_reached_2eproto();   // 0x0000000140CF04C0

extern Object_140CF0480* LevelLandmarkReached_default_instance_;   // 0x0000000141CFC6A8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LevelLandmarkReached_descriptor_;   // 0x0000000141E75B10

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CF0430
void sub_0000000140CF0430()
{
    sub_0000000140CF03A0();
    void* pType = LevelLandmarkReached_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_game_level_landmark_reached_2eproto();
        pType = LevelLandmarkReached_default_instance_;
    }
    void* pName = (void*)LevelLandmarkReached_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
