// Registers this type's descriptor with the reflection registry.
void sub_0000000140CF6B90();   // 0x0000000140CF6B90
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_performance_decrease_update_2eproto();   // 0x0000000140CF6CB0

extern void* PerformanceDecreaseUpdate_default_instance_;   // 0x0000000141CFC6C8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* PerformanceDecreaseUpdate_descriptor_;   // 0x0000000141E75B70

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CF6C20
void sub_0000000140CF6C20()
{
    sub_0000000140CF6B90();
    void* pType = PerformanceDecreaseUpdate_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_performance_decrease_update_2eproto();
        pType = PerformanceDecreaseUpdate_default_instance_;
    }
    void* pName = (void*)PerformanceDecreaseUpdate_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
