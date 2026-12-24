// Registers this type's descriptor with the reflection registry.
void sub_0000000140CF95E0();   // 0x0000000140CF95E0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_item_trade_completed_2eproto();   // 0x0000000140CF9700

extern void* TradeTransactionCompleted_default_instance_;   // 0x0000000141CFC6D0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* TradeTransactionCompleted_descriptor_;   // 0x0000000141E75B90

void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CF9670
void sub_0000000140CF9670()
{
    sub_0000000140CF95E0();
    void* pType = TradeTransactionCompleted_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_trade_completed_2eproto();
        pType = TradeTransactionCompleted_default_instance_;
    }
    void* pName = (void*)TradeTransactionCompleted_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pType);
}
