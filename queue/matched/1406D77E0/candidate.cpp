// Registers this type's descriptor with the reflection registry.
void sub_00000001406D7750();   // 0x00000001406D7750
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_player_report_2eproto();   // 0x00000001406D7870

extern void* PlayerReport_default_instance_;   // 0x0000000141CEDC38
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* PlayerReport_descriptor_;   // 0x0000000141E09278

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D77E0
void sub_00000001406D77E0()
{
    sub_00000001406D7750();
    void* pType = PlayerReport_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_player_report_2eproto();
        pType = PlayerReport_default_instance_;
    }
    void* pName = (void*)PlayerReport_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
