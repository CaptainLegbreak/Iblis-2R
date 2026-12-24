// Ported by tools/clone_port.py from the verified 0x00000001406E5280 (sub_00000001406E5280): the same code once relocations are masked.
void sub_0000000140CE22D0(void* p1, void* p2);   // 0x0000000140CE22D0
void protobuf_AddDesc_item_consumed_2eproto();   // 0x0000000140CE23F0
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
struct sub_0000000140CE23B0_Object;
extern sub_0000000140CE23B0_Object* ItemConsumed_default_instance_;   // 0x0000000141CFC638
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemConsumed_descriptor_;   // 0x0000000141E759E8

// 0x0000000140CE2360
void sub_0000000140CE2360(void* p1, void* p2)
{
    sub_0000000140CE22D0(p1, p2);
    void* pValue = (void*)ItemConsumed_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_consumed_2eproto();
        pValue = (void*)ItemConsumed_default_instance_;
    }
    void* pKey = (void*)ItemConsumed_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
