// Registers this type's descriptor with the reflection registry.
void sub_0000000140D7AE60();   // 0x0000000140D7AE60
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_performance_decrease_update_2eproto();   // 0x0000000140D7AF80

extern void* g_0000000141DEB8F8;   // 0x0000000141DEB8F8
extern void* g_0000000141F64DE0;   // 0x0000000141F64DE0

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D7AEF0
void sub_0000000140D7AEF0()
{
    sub_0000000140D7AE60();
    void* pType = g_0000000141DEB8F8;
    if (!pType)
    {
        protobuf_AddDesc_performance_decrease_update_2eproto();
        pType = g_0000000141DEB8F8;
    }
    void* pName = g_0000000141F64DE0;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
