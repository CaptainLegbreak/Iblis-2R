void sub_00000001406CD5E0(void* p1, void* p2);   // 0x00000001406CD5E0
void protobuf_AddDesc_common_character_details_2eproto();   // 0x00000001406CD700
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

extern void* g_0000000141CEDBF8;   // 0x0000000141CEDBF8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterDetails_descriptor_;   // 0x0000000141E091B8

// 0x00000001406CD670
void sub_00000001406CD670(void* p1, void* p2)
{
    sub_00000001406CD5E0(p1, p2);
    void* pType = g_0000000141CEDBF8;
    if (!pType)
    {
        protobuf_AddDesc_common_character_details_2eproto();
        pType = g_0000000141CEDBF8;
    }
    void* pKey = (void*)CharacterDetails_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}
