void sub_0000000140731B60(void* p1, void* p2);   // 0x0000000140731B60
void protobuf_AddDesc_item_chronicle_added_2eproto();   // 0x0000000140731C80
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140731C40_Object;
extern sub_0000000140731C40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141DDCDC8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemChronicleAdded_descriptor_;   // 0x0000000141EF8368

// 0x0000000140731BF0
void sub_0000000140731BF0(void* p1, void* p2)
{
    sub_0000000140731B60(p1, p2);
    sub_0000000140731C40_Object* pType = ItemChronicleAdded_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_chronicle_added_2eproto();
        pType = ItemChronicleAdded_default_instance_;
    }
    void* pKey = (void*)ItemChronicleAdded_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
