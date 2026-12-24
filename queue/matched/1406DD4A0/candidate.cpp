// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DD410();   // 0x00000001406DD410
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_graphics_2eproto();   // 0x00000001406DD530
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406DD4F0;
extern Object_00000001406DD4F0* g_0000000141CEDC58;   // 0x0000000141CEDC58
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GraphicsSettings_descriptor_;   // 0x0000000141E092D8

// 0x00000001406DD4A0
void sub_00000001406DD4A0()
{
    sub_00000001406DD410();
    if (!((void*)g_0000000141CEDC58))
    {
        protobuf_AddDesc_settings_game_graphics_2eproto();
    }
    void* pRecord = (void*)g_0000000141CEDC58;
    void* pKey = (void*)GraphicsSettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
