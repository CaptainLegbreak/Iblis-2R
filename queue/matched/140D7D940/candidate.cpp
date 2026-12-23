// Registers this type's descriptor with the reflection registry.
void sub_0000000140D7D8B0();   // 0x0000000140D7D8B0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_item_trade_completed_2eproto();   // 0x0000000140D7D9D0

extern void* TradeTransactionCompleted_default_instance_;   // 0x0000000141DEB900
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* TradeTransactionCompleted_descriptor_;   // 0x0000000141F64E00

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D7D940
void sub_0000000140D7D940()
{
    sub_0000000140D7D8B0();
    void* pType = TradeTransactionCompleted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_trade_completed_2eproto();
        pType = TradeTransactionCompleted_default_instance_;
    }
    void* pName = (void*)TradeTransactionCompleted_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
