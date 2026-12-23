void sub_0000000140757140(void* p1, void* p2);   // 0x0000000140757140
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x0000000140757260
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
extern void* g_0000000141DDCEA8;   // 0x0000000141DDCEA8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameplaySettings_descriptor_;   // 0x0000000141EF85F8

// 0x00000001407571D0
void sub_00000001407571D0(void* p1, void* p2)
{
    sub_0000000140757140(p1, p2);
    void* pValue = g_0000000141DDCEA8;
    if (!pValue)
    {
        protobuf_AddDesc_settings_game_gameplay_2eproto();
        pValue = g_0000000141DDCEA8;
    }
    void* pKey = (void*)GameplaySettings_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
