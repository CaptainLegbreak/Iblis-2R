// Registers this type's descriptor with the reflection registry.
void sub_00000001406D8B30();   // 0x00000001406D8B30
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_common_user_data_2eproto();   // 0x00000001406D8C50

extern void* g_0000000141CEDC40;   // 0x0000000141CEDC40
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UserData_descriptor_;   // 0x0000000141E09290

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D8BC0
void sub_00000001406D8BC0()
{
    sub_00000001406D8B30();
    void* pType = g_0000000141CEDC40;
    if (!pType)
    {
        protobuf_AddDesc_common_user_data_2eproto();
        pType = g_0000000141CEDC40;
    }
    void* pName = (void*)UserData_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
