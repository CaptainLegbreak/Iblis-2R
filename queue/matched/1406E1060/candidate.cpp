// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406E0FD0();   // 0x00000001406E0FD0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x00000001406E10F0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406E10B0;
extern Object_00000001406E10B0* g_0000000141CEDC68;   // 0x0000000141CEDC68
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AutoMapSettings_descriptor_;   // 0x0000000141E09300

// 0x00000001406E1060
void sub_00000001406E1060()
{
    sub_00000001406E0FD0();
    if (!((void*)g_0000000141CEDC68))
    {
        protobuf_AddDesc_settings_game_automap_2eproto();
    }
    void* pRecord = (void*)g_0000000141CEDC68;
    void* pKey = (void*)AutoMapSettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
