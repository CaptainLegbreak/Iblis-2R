void sub_00000001406C69B0(void* p1, void* p2);   // 0x00000001406C69B0
void protobuf_AddDesc_item_transmogrified_2eproto();   // 0x00000001406C6AD0
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406C6A90_Object;
extern sub_00000001406C6A90_Object* ItemTransmogrified_default_instance_;   // 0x0000000141CEDBC8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemTransmogrified_descriptor_;   // 0x0000000141E09138

// 0x00000001406C6A40
void sub_00000001406C6A40(void* p1, void* p2)
{
    sub_00000001406C69B0(p1, p2);
    sub_00000001406C6A90_Object* pType = ItemTransmogrified_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_transmogrified_2eproto();
        pType = ItemTransmogrified_default_instance_;
    }
    void* pKey = (void*)ItemTransmogrified_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}
