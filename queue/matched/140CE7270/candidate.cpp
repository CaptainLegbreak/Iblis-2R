// Ported by tools/clone_port.py from the verified 0x00000001406E5280 (sub_00000001406E5280): the same code once relocations are masked.
void sub_0000000140CE71E0(void* p1, void* p2);   // 0x0000000140CE71E0
void protobuf_AddDesc_item_picked_up_2eproto();   // 0x0000000140CE7300
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
struct sub_0000000140CE72C0_Object;
extern sub_0000000140CE72C0_Object* ItemPickedUp_default_instance_;   // 0x0000000141CFC660
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemPickedUp_descriptor_;   // 0x0000000141E75A40

// 0x0000000140CE7270
void sub_0000000140CE7270(void* p1, void* p2)
{
    sub_0000000140CE71E0(p1, p2);
    void* pValue = (void*)ItemPickedUp_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_picked_up_2eproto();
        pValue = (void*)ItemPickedUp_default_instance_;
    }
    void* pKey = (void*)ItemPickedUp_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
