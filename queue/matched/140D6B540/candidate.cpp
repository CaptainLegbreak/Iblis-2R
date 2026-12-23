// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_0000000140D6B4B0(void* p1, void* p2);   // 0x0000000140D6B4B0
void protobuf_AddDesc_item_picked_up_2eproto();   // 0x0000000140D6B5D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct sub_0000000140D6B590_Object;
extern sub_0000000140D6B590_Object* ItemPickedUp_default_instance_;   // 0x0000000141DEB890
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemPickedUp_descriptor_;   // 0x0000000141F64CB0

// 0x0000000140D6B540
void sub_0000000140D6B540(void* p1, void* p2)
{
    sub_0000000140D6B4B0(p1, p2);
    void* pValue = (void*)ItemPickedUp_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_picked_up_2eproto();
        pValue = (void*)ItemPickedUp_default_instance_;
    }
    void* pKey = (void*)ItemPickedUp_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
