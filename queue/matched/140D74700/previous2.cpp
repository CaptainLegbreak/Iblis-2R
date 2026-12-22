struct Object_140D74750;
// Registers this type's descriptor with the reflection registry.
void sub_0000000140D74670();   // 0x0000000140D74670
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_game_level_landmark_reached_2eproto();   // 0x0000000140D74790

extern Object_140D74750* g_0000000141DEB8D8;   // 0x0000000141DEB8D8
extern void* g_0000000141F64D80;   // 0x0000000141F64D80

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D74700
void sub_0000000140D74700()
{
    sub_0000000140D74670();
    void* pType = g_0000000141DEB8D8;
    if (!pType)
    {
        protobuf_AddDesc_game_level_landmark_reached_2eproto();
        pType = g_0000000141DEB8D8;
    }
    void* pName = g_0000000141F64D80;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
