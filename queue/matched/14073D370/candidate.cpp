void sub_000000014073D2E0(void* p1, void* p2);   // 0x000000014073D2E0
void protobuf_AddDesc_common_character_details_2eproto();   // 0x000000014073D400
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE08;   // 0x0000000141DDCE08
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterDetails_descriptor_;   // 0x0000000141EF8420

// 0x000000014073D370
void sub_000000014073D370(void* p1, void* p2)
{
    sub_000000014073D2E0(p1, p2);
    void* pType = g_0000000141DDCE08;
    if (!pType)
    {
        protobuf_AddDesc_common_character_details_2eproto();
        pType = g_0000000141DDCE08;
    }
    void* pKey = (void*)CharacterDetails_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
