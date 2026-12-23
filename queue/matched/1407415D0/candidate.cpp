// Registers this type's descriptor with the reflection registry.
void sub_0000000140741540();   // 0x0000000140741540
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_character_deleted_2eproto();   // 0x0000000140741660

extern void* CharacterDeleted_default_instance_;   // 0x0000000141DDCE20
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterDeleted_descriptor_;   // 0x0000000141EF8460

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001407415D0
void sub_00000001407415D0()
{
    sub_0000000140741540();
    void* pType = CharacterDeleted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_character_deleted_2eproto();
        pType = CharacterDeleted_default_instance_;
    }
    void* pName = (void*)CharacterDeleted_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
