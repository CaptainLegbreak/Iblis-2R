struct Object_140D75A90;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140D759B0();   // 0x0000000140D759B0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140D75AD0

extern Object_140D75A90* g_0000000141DEB8E0;   // 0x0000000141DEB8E0
extern void* g_0000000141F64DA0;   // 0x0000000141F64DA0

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D75A40
void sub_0000000140D75A40()
{
    sub_0000000140D759B0();
    void* pType = g_0000000141DEB8E0;
    if (!pType)
    {
        protobuf_AddDesc_user_report_V4_2eproto();
        pType = g_0000000141DEB8E0;
    }
    void* pName = g_0000000141F64DA0;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
