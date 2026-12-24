void sub_00000001406E51F0(void* p1, void* p2);   // 0x00000001406E51F0
void protobuf_AddDesc_settings_game_accessibility_2eproto();   // 0x00000001406E5310
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
extern void* g_0000000141CEDC88;   // 0x0000000141CEDC88
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* AccessibilitySettings_descriptor_;   // 0x0000000141E09360

// 0x00000001406E5280
void sub_00000001406E5280(void* p1, void* p2)
{
    sub_00000001406E51F0(p1, p2);
    void* pValue = g_0000000141CEDC88;
    if (!pValue)
    {
        protobuf_AddDesc_settings_game_accessibility_2eproto();
        pValue = g_0000000141CEDC88;
    }
    void* pKey = (void*)AccessibilitySettings_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
