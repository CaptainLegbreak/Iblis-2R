struct Owned_140718EE0;
void sub_00000001407122B0(void* pFirst, void* pSecond);   // 0x00000001407122B0
void protobuf_AddDesc_network_bgs_login_attempt_2eproto();   // 0x00000001407123D0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140712390;

void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern Owned_140712390* g_0000000141DDCD10;   // 0x0000000141DDCD10
extern void* g_0000000141EF8190;   // 0x0000000141EF8190

// Makes sure the shared instance exists, then registers it with the current context.
// 0x0000000140712340
void sub_0000000140712340(void* pFirst, void* pSecond)
{
    sub_00000001407122B0(pFirst, pSecond);
    Owned_140712390* pInstance = g_0000000141DDCD10;
    if (pInstance == nullptr)
    {
        protobuf_AddDesc_network_bgs_login_attempt_2eproto();
        pInstance = g_0000000141DDCD10;
    }
    void* pGlobal = g_0000000141EF8190;
    void* pContext = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pContext, pGlobal, reinterpret_cast<Owned_140718EE0*>(pInstance));
}
