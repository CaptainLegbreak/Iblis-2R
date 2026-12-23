void sub_0000000140754EF0(void* p1, void* p2);   // 0x0000000140754EF0
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x0000000140755010
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
extern void* g_0000000141DDCE98;   // 0x0000000141DDCE98
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AccessibilitySettings_descriptor_;   // 0x0000000141EF85C8

// 0x0000000140754F80
void sub_0000000140754F80(void* p1, void* p2)
{
    sub_0000000140754EF0(p1, p2);
    void* pValue = g_0000000141DDCE98;
    if (!pValue)
    {
        protobuf_AddDesc_settings_game_accessibility_2eproto();
        pValue = g_0000000141DDCE98;
    }
    void* pKey = (void*)AccessibilitySettings_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}
