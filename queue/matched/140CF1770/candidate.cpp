struct Object_140CF17C0;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140CF16E0();   // 0x0000000140CF16E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140CF1800

extern Object_140CF17C0* UserReportV4_default_instance_;   // 0x0000000141CFC6B0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UserReportV4_descriptor_;   // 0x0000000141E75B30

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CF1770
void sub_0000000140CF1770()
{
    sub_0000000140CF16E0();
    void* pType = UserReportV4_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_user_report_V4_2eproto();
        pType = UserReportV4_default_instance_;
    }
    void* pName = (void*)UserReportV4_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
