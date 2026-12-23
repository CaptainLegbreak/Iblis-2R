// Registers this type's descriptor with the reflection registry.
void sub_0000000140748830();   // 0x0000000140748830
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_common_user_data_2eproto();   // 0x0000000140748950

extern void* g_0000000141DDCE50;   // 0x0000000141DDCE50
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UserData_descriptor_;   // 0x0000000141EF84F8

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001407488C0
void sub_00000001407488C0()
{
    sub_0000000140748830();
    void* pType = g_0000000141DDCE50;
    if (!pType)
    {
        protobuf_AddDesc_common_user_data_2eproto();
        pType = g_0000000141DDCE50;
    }
    void* pName = (void*)UserData_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
