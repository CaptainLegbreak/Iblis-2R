struct Owned_1406A91E0;
void sub_00000001406A25B0(void* pFirst, void* pSecond);   // 0x00000001406A25B0
void protobuf_AddDesc_network_bgs_login_attempt_2eproto();   // 0x00000001406A26D0
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A2690;

void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

extern Owned_1406A2690* BGSLoginAttempt_default_instance_;   // 0x0000000141CEDB00
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSLoginAttempt_descriptor_;   // 0x0000000141E08F28

// Makes sure the shared instance exists, then registers it with the current context.
// 0x00000001406A2640
void sub_00000001406A2640(void* pFirst, void* pSecond)
{
    sub_00000001406A25B0(pFirst, pSecond);
    Owned_1406A2690* pInstance = BGSLoginAttempt_default_instance_;
    if (pInstance == nullptr)
    {
        protobuf_AddDesc_network_bgs_login_attempt_2eproto();
        pInstance = BGSLoginAttempt_default_instance_;
    }
    void* pGlobal = (void*)BGSLoginAttempt_descriptor_;
    void* pContext = sub_00000001409F0070();
    sub_00000001409F03A0(pContext, pGlobal, reinterpret_cast<Owned_1406A91E0*>(pInstance));
}
