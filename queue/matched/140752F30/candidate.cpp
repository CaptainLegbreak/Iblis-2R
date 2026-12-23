// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_0000000140752EA0();   // 0x0000000140752EA0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_online_creation_2eproto();   // 0x0000000140752FC0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct Object_0000000140752F80;
extern Object_0000000140752F80* OnlineGameCreationSettings_default_instance_;   // 0x0000000141DDCE88
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* OnlineGameCreationSettings_descriptor_;   // 0x0000000141EF8590

// 0x0000000140752F30
void sub_0000000140752F30()
{
    sub_0000000140752EA0();
    if (!((void*)OnlineGameCreationSettings_default_instance_))
    {
        protobuf_AddDesc_settings_game_online_creation_2eproto();
    }
    void* pRecord = (void*)OnlineGameCreationSettings_default_instance_;
    void* pKey = (void*)OnlineGameCreationSettings_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}
