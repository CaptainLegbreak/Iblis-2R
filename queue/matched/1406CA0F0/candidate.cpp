void sub_00000001406CA060(void* p1, void* p2);   // 0x00000001406CA060
void protobuf_AddDesc_item_bought_2eproto();   // 0x00000001406CA180
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406CA140_Object;
extern sub_00000001406CA140_Object* ItemBought_default_instance_;   // 0x0000000141CEDBE0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemBought_descriptor_;   // 0x0000000141E09180

// 0x00000001406CA0F0
void sub_00000001406CA0F0(void* p1, void* p2)
{
    sub_00000001406CA060(p1, p2);
    sub_00000001406CA140_Object* pType = ItemBought_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_bought_2eproto();
        pType = ItemBought_default_instance_;
    }
    void* pKey = (void*)ItemBought_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}
