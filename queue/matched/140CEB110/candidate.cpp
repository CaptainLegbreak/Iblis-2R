// Ported by tools/clone_port.py from the verified 0x00000001406E5280 (sub_00000001406E5280): the same code once relocations are masked.
void sub_0000000140CEB080(void* p1, void* p2);   // 0x0000000140CEB080
void protobuf_AddDesc_item_identified_2eproto();   // 0x0000000140CEB1A0
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
struct Object_140CEB160;
extern Object_140CEB160* ItemIdentified_default_instance_;   // 0x0000000141CFC680
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemIdentified_descriptor_;   // 0x0000000141E75AA8

// 0x0000000140CEB110
void sub_0000000140CEB110(void* p1, void* p2)
{
    sub_0000000140CEB080(p1, p2);
    void* pValue = (void*)ItemIdentified_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_identified_2eproto();
        pValue = (void*)ItemIdentified_default_instance_;
    }
    void* pKey = (void*)ItemIdentified_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
