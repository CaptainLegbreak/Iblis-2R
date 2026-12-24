struct Object_140CEF630;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140CEF550();   // 0x0000000140CEF550
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_lobby_activity_changed_2eproto();   // 0x0000000140CEF670

extern Object_140CEF630* LobbyActivityChanged_default_instance_;   // 0x0000000141CFC6A0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LobbyActivityChanged_descriptor_;   // 0x0000000141E75B00

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CEF5E0
void sub_0000000140CEF5E0()
{
    sub_0000000140CEF550();
    void* pType = LobbyActivityChanged_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_lobby_activity_changed_2eproto();
        pType = LobbyActivityChanged_default_instance_;
    }
    void* pName = (void*)LobbyActivityChanged_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
