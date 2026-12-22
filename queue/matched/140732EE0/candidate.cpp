void sub_0000000140732E50(void* p1, void* p2);   // 0x0000000140732E50
void protobuf_AddDesc_common_item_detailed_state_2eproto();   // 0x0000000140732F70
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_0000000140732F30_Object;
extern sub_0000000140732F30_Object* g_0000000141DDCDD0;   // 0x0000000141DDCDD0
extern void* g_0000000141EF8388;   // 0x0000000141EF8388

// 0x0000000140732EE0
void sub_0000000140732EE0(void* p1, void* p2)
{
    sub_0000000140732E50(p1, p2);
    sub_0000000140732F30_Object* pType = g_0000000141DDCDD0;
    if (!pType)
    {
        protobuf_AddDesc_common_item_detailed_state_2eproto();
        pType = g_0000000141DDCDD0;
    }
    void* pKey = g_0000000141EF8388;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
