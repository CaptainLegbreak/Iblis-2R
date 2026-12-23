// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_0000000140D66530(void* p1, void* p2);   // 0x0000000140D66530
void protobuf_AddDesc_item_consumed_2eproto();   // 0x0000000140D66650
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct sub_0000000140D66610_Object;
extern sub_0000000140D66610_Object* ItemConsumed_default_instance_;   // 0x0000000141DEB868
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemConsumed_descriptor_;   // 0x0000000141F64C58

// 0x0000000140D665C0
void sub_0000000140D665C0(void* p1, void* p2)
{
    sub_0000000140D66530(p1, p2);
    void* pValue = (void*)ItemConsumed_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_consumed_2eproto();
        pValue = (void*)ItemConsumed_default_instance_;
    }
    void* pKey = (void*)ItemConsumed_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
