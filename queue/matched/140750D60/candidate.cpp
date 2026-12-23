// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_0000000140750CD0();   // 0x0000000140750CD0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_game_automap_2eproto();   // 0x0000000140750DF0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct Object_0000000140750DB0;
extern Object_0000000140750DB0* g_0000000141DDCE78;   // 0x0000000141DDCE78
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AutoMapSettings_descriptor_;   // 0x0000000141EF8568

// 0x0000000140750D60
void sub_0000000140750D60()
{
    sub_0000000140750CD0();
    if (!((void*)g_0000000141DDCE78))
    {
        protobuf_AddDesc_settings_game_automap_2eproto();
    }
    void* pRecord = (void*)g_0000000141DDCE78;
    void* pKey = (void*)AutoMapSettings_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}
