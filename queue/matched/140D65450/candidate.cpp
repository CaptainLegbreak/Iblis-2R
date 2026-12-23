void sub_0000000140D653C0(void* p1, void* p2);   // 0x0000000140D653C0
void protobuf_AddDesc_item_imbued_2eproto();   // 0x0000000140D654E0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140D654A0_Object;
extern sub_0000000140D654A0_Object* ItemImbued_default_instance_;   // 0x0000000141DEB860
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemImbued_descriptor_;   // 0x0000000141F64C40

// 0x0000000140D65450
void sub_0000000140D65450(void* p1, void* p2)
{
    sub_0000000140D653C0(p1, p2);
    sub_0000000140D654A0_Object* pType = ItemImbued_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_imbued_2eproto();
        pType = ItemImbued_default_instance_;
    }
    void* pKey = (void*)ItemImbued_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
