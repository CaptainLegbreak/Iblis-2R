void sub_00000001406CC600(void* p1, void* p2);   // 0x00000001406CC600
void protobuf_AddDesc_item_sold_2eproto();   // 0x00000001406CC720
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406CC6E0_Object;
extern sub_00000001406CC6E0_Object* ItemSold_default_instance_;   // 0x0000000141CEDBF0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemSold_descriptor_;   // 0x0000000141E091A0

// 0x00000001406CC690
void sub_00000001406CC690(void* p1, void* p2)
{
    sub_00000001406CC600(p1, p2);
    sub_00000001406CC6E0_Object* pType = ItemSold_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_sold_2eproto();
        pType = ItemSold_default_instance_;
    }
    void* pKey = (void*)ItemSold_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}
