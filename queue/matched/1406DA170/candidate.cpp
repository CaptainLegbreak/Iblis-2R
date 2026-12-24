// Registers this type's descriptor with the reflection registry.
void sub_00000001406DA0E0();   // 0x00000001406DA0E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x00000001406DA200

extern void* AudioSettings_default_instance_;   // 0x0000000141CEDC48
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AudioSettings_descriptor_;   // 0x0000000141E092A8

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406DA170
void sub_00000001406DA170()
{
    sub_00000001406DA0E0();
    void* pType = AudioSettings_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_settings_game_audio_2eproto();
        pType = AudioSettings_default_instance_;
    }
    void* pName = (void*)AudioSettings_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
