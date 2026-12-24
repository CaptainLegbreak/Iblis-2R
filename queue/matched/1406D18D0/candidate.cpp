// Registers this type's descriptor with the reflection registry.
void sub_00000001406D1840();   // 0x00000001406D1840
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_character_deleted_2eproto();   // 0x00000001406D1960

extern void* CharacterDeleted_default_instance_;   // 0x0000000141CEDC10
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterDeleted_descriptor_;   // 0x0000000141E091F8

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D18D0
void sub_00000001406D18D0()
{
    sub_00000001406D1840();
    void* pType = CharacterDeleted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_character_deleted_2eproto();
        pType = CharacterDeleted_default_instance_;
    }
    void* pName = (void*)CharacterDeleted_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
