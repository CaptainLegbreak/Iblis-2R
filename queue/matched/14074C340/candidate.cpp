// Registers this type's descriptor with the reflection registry.
void sub_000000014074C2B0();   // 0x000000014074C2B0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_settings_game_global_creation_2eproto();   // 0x000000014074C3D0

struct Object_000000014074C390;
extern Object_000000014074C390* GlobalGameCreationSettings_default_instance_;   // 0x0000000141DDCE60
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GlobalGameCreationSettings_descriptor_;   // 0x0000000141EF8528

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014074C340
void sub_000000014074C340()
{
    sub_000000014074C2B0();
    void* pType = (void*)GlobalGameCreationSettings_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_settings_game_global_creation_2eproto();
        pType = (void*)GlobalGameCreationSettings_default_instance_;
    }
    void* pName = (void*)GlobalGameCreationSettings_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
