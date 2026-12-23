// Registers this type's descriptor with the reflection registry.
void sub_0000000140742870();   // 0x0000000140742870
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_character_converted_2eproto();   // 0x0000000140742990

extern void* CharacterConverted_default_instance_;   // 0x0000000141DDCE28
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterConverted_descriptor_;   // 0x0000000141EF8488

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140742900
void sub_0000000140742900()
{
    sub_0000000140742870();
    void* pType = CharacterConverted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_character_converted_2eproto();
        pType = CharacterConverted_default_instance_;
    }
    void* pName = (void*)CharacterConverted_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
