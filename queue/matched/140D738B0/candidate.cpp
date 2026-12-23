struct Object_140D73900;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140D73820();   // 0x0000000140D73820
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_frontend_lobby_activity_changed_2eproto();   // 0x0000000140D73940

extern Object_140D73900* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* LobbyActivityChanged_descriptor_;   // 0x0000000141F64D70

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D738B0
void sub_0000000140D738B0()
{
    sub_0000000140D73820();
    void* pType = LobbyActivityChanged_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_frontend_lobby_activity_changed_2eproto();
        pType = LobbyActivityChanged_default_instance_;
    }
    void* pName = (void*)LobbyActivityChanged_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
