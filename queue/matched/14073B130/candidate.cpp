void sub_000000014073B0A0(void* p1, void* p2);   // 0x000000014073B0A0
void protobuf_AddDesc_item_repaired_2eproto();   // 0x000000014073B1C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_000000014073B180_Object;
extern sub_000000014073B180_Object* ItemRepaired_default_instance_;   // 0x0000000141DDCDF8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemRepaired_descriptor_;   // 0x0000000141EF83F8

// 0x000000014073B130
void sub_000000014073B130(void* p1, void* p2)
{
    sub_000000014073B0A0(p1, p2);
    sub_000000014073B180_Object* pType = ItemRepaired_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_repaired_2eproto();
        pType = ItemRepaired_default_instance_;
    }
    void* pKey = (void*)ItemRepaired_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
