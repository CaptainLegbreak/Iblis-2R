// Registers this type's descriptor with the reflection registry.
void sub_00000001407439E0();   // 0x00000001407439E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_client_mouse_click_2eproto();   // 0x0000000140743B00

extern void* MouseClick_default_instance_;   // 0x0000000141DDCE30
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MouseClick_descriptor_;   // 0x0000000141EF8498

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140743A70
void sub_0000000140743A70()
{
    sub_00000001407439E0();
    void* pType = MouseClick_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_client_mouse_click_2eproto();
        pType = MouseClick_default_instance_;
    }
    void* pName = (void*)MouseClick_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
