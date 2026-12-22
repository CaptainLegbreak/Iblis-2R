// Registers this type's descriptor with the reflection registry.
void sub_0000000140D7D8B0();   // 0x0000000140D7D8B0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_item_trade_completed_2eproto();   // 0x0000000140D7D9D0

extern void* g_0000000141DEB900;   // 0x0000000141DEB900
extern void* g_0000000141F64E00;   // 0x0000000141F64E00

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D7D940
void sub_0000000140D7D940()
{
    sub_0000000140D7D8B0();
    void* pType = g_0000000141DEB900;
    if (!pType)
    {
        protobuf_AddDesc_item_trade_completed_2eproto();
        pType = g_0000000141DEB900;
    }
    void* pName = g_0000000141F64E00;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
