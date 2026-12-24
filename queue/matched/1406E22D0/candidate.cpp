// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406E2240();   // 0x00000001406E2240
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_ui_2eproto();   // 0x00000001406E2360
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001406E2320;
extern Object_00000001406E2320* g_0000000141CEDC70;   // 0x0000000141CEDC70
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UISettings_descriptor_;   // 0x0000000141E09318

// 0x00000001406E22D0
void sub_00000001406E22D0()
{
    sub_00000001406E2240();
    if (!((void*)g_0000000141CEDC70))
    {
        protobuf_AddDesc_settings_game_ui_2eproto();
    }
    void* pRecord = (void*)g_0000000141CEDC70;
    void* pKey = (void*)UISettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}
