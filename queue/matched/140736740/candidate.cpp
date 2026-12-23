void sub_00000001407366B0(void* p1, void* p2);   // 0x00000001407366B0
void protobuf_AddDesc_item_transmogrified_2eproto();   // 0x00000001407367D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140736790_Object;
extern sub_0000000140736790_Object* ItemTransmogrified_default_instance_;   // 0x0000000141DDCDD8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemTransmogrified_descriptor_;   // 0x0000000141EF83A0

// 0x0000000140736740
void sub_0000000140736740(void* p1, void* p2)
{
    sub_00000001407366B0(p1, p2);
    sub_0000000140736790_Object* pType = ItemTransmogrified_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_transmogrified_2eproto();
        pType = ItemTransmogrified_default_instance_;
    }
    void* pKey = (void*)ItemTransmogrified_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
