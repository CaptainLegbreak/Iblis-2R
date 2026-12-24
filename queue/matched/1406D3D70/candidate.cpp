// Registers this type's descriptor with the reflection registry.
void sub_00000001406D3CE0();   // 0x00000001406D3CE0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_client_mouse_click_2eproto();   // 0x00000001406D3E00

extern void* MouseClick_default_instance_;   // 0x0000000141CEDC20
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MouseClick_descriptor_;   // 0x0000000141E09230

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D3D70
void sub_00000001406D3D70()
{
    sub_00000001406D3CE0();
    void* pType = MouseClick_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_client_mouse_click_2eproto();
        pType = MouseClick_default_instance_;
    }
    void* pName = (void*)MouseClick_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
