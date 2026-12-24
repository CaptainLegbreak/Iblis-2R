// Registers this type's descriptor with the reflection registry.
void sub_00000001406DC5B0();   // 0x00000001406DC5B0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_settings_game_global_creation_2eproto();   // 0x00000001406DC6D0

struct Object_00000001406DC690;
extern Object_00000001406DC690* GlobalGameCreationSettings_default_instance_;   // 0x0000000141CEDC50
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GlobalGameCreationSettings_descriptor_;   // 0x0000000141E092C0

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406DC640
void sub_00000001406DC640()
{
    sub_00000001406DC5B0();
    void* pType = (void*)GlobalGameCreationSettings_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_settings_game_global_creation_2eproto();
        pType = (void*)GlobalGameCreationSettings_default_instance_;
    }
    void* pName = (void*)GlobalGameCreationSettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
