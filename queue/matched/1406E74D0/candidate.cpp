void sub_00000001406E7440(void* p1, void* p2);   // 0x00000001406E7440
void protobuf_AddDesc_settings_game_gameplay_2eproto();   // 0x00000001406E7560
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
extern void* g_0000000141CEDC98;   // 0x0000000141CEDC98
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameplaySettings_descriptor_;   // 0x0000000141E09390

// 0x00000001406E74D0
void sub_00000001406E74D0(void* p1, void* p2)
{
    sub_00000001406E7440(p1, p2);
    void* pValue = g_0000000141CEDC98;
    if (!pValue)
    {
        protobuf_AddDesc_settings_game_gameplay_2eproto();
        pValue = g_0000000141CEDC98;
    }
    void* pKey = (void*)GameplaySettings_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
