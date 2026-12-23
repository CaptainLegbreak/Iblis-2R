void sub_0000000140732E50(void* p1, void* p2);   // 0x0000000140732E50
void protobuf_AddDesc_common_item_detailed_state_2eproto();   // 0x0000000140732F70
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140732F30_Object;
extern sub_0000000140732F30_Object* ItemDetails_default_instance_;   // 0x0000000141DDCDD0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemDetails_descriptor_;   // 0x0000000141EF8388

// 0x0000000140732EE0
void sub_0000000140732EE0(void* p1, void* p2)
{
    sub_0000000140732E50(p1, p2);
    sub_0000000140732F30_Object* pType = ItemDetails_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_common_item_detailed_state_2eproto();
        pType = ItemDetails_default_instance_;
    }
    void* pKey = (void*)ItemDetails_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
