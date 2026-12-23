void sub_0000000140739D60(void* p1, void* p2);   // 0x0000000140739D60
void protobuf_AddDesc_item_bought_2eproto();   // 0x0000000140739E80
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140739E40_Object;
extern sub_0000000140739E40_Object* ItemBought_default_instance_;   // 0x0000000141DDCDF0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemBought_descriptor_;   // 0x0000000141EF83E8

// 0x0000000140739DF0
void sub_0000000140739DF0(void* p1, void* p2)
{
    sub_0000000140739D60(p1, p2);
    sub_0000000140739E40_Object* pType = ItemBought_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_bought_2eproto();
        pType = ItemBought_default_instance_;
    }
    void* pKey = (void*)ItemBought_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
