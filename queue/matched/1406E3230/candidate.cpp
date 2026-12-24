// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406E31A0();   // 0x00000001406E31A0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_online_creation_2eproto();   // 0x00000001406E32C0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406E3280;
extern Object_00000001406E3280* OnlineGameCreationSettings_default_instance_;   // 0x0000000141CEDC78
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* OnlineGameCreationSettings_descriptor_;   // 0x0000000141E09328

// 0x00000001406E3230
void sub_00000001406E3230()
{
    sub_00000001406E31A0();
    if (!((void*)OnlineGameCreationSettings_default_instance_))
    {
        protobuf_AddDesc_settings_game_online_creation_2eproto();
    }
    void* pRecord = (void*)OnlineGameCreationSettings_default_instance_;
    void* pKey = (void*)OnlineGameCreationSettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
