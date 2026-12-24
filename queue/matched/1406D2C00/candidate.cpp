// Registers this type's descriptor with the reflection registry.
void sub_00000001406D2B70();   // 0x00000001406D2B70
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_character_converted_2eproto();   // 0x00000001406D2C90

extern void* CharacterConverted_default_instance_;   // 0x0000000141CEDC18
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterConverted_descriptor_;   // 0x0000000141E09220

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D2C00
void sub_00000001406D2C00()
{
    sub_00000001406D2B70();
    void* pType = CharacterConverted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_character_converted_2eproto();
        pType = CharacterConverted_default_instance_;
    }
    void* pName = (void*)CharacterConverted_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
