// Registers this type's descriptor with the reflection registry.
void sub_0000000140747450();   // 0x0000000140747450
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_player_report_2eproto();   // 0x0000000140747570

extern void* PlayerReport_default_instance_;   // 0x0000000141DDCE48
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* PlayerReport_descriptor_;   // 0x0000000141EF84E0

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001407474E0
void sub_00000001407474E0()
{
    sub_0000000140747450();
    void* pType = PlayerReport_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_player_report_2eproto();
        pType = PlayerReport_default_instance_;
    }
    void* pName = (void*)PlayerReport_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
