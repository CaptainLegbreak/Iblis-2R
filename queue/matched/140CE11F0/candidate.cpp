void sub_0000000140CE1160(void* p1, void* p2);   // 0x0000000140CE1160
void protobuf_AddDesc_item_imbued_2eproto();   // 0x0000000140CE1280
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_0000000140CE1240_Object;
extern sub_0000000140CE1240_Object* ItemImbued_default_instance_;   // 0x0000000141CFC630
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemImbued_descriptor_;   // 0x0000000141E759D0

// 0x0000000140CE11F0
void sub_0000000140CE11F0(void* p1, void* p2)
{
    sub_0000000140CE1160(p1, p2);
    sub_0000000140CE1240_Object* pType = ItemImbued_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_imbued_2eproto();
        pType = ItemImbued_default_instance_;
    }
    void* pKey = (void*)ItemImbued_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}
