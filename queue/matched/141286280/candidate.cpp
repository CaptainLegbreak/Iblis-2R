// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000141286370
{
    virtual ~Deletable_0000000141286370();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141286370* LogonRequest_default_instance_;   // 0x0000000141E10350
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141286370* g_0000000141E10358;   // 0x0000000141E10358
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141286370* g_0000000141E10360;   // 0x0000000141E10360
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141286370* g_0000000141E10348;   // 0x0000000141E10348
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogonRequest_descriptor_;   // 0x0000000141F67A60
extern void* VerifyAuthTokenRequest_descriptor_;   // 0x0000000141F67A38
extern void* GenerateAuthTokenRequest_descriptor_;   // 0x0000000141F67A50
extern void* GenerateAuthTokenResponse_descriptor_;   // 0x0000000141F67A68

void sub_00000001412861F0(void* p1, void* p2);   // 0x00000001412861F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();   // 0x0000000141286430
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141286280
void* sub_0000000141286280(void* p1, void* p2)
{
    sub_00000001412861F0(p1, p2);
    Deletable_0000000141286370* pFirst = LogonRequest_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pFirst = LogonRequest_default_instance_;
    }
    void* pFirstName = LogonRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141286370* pSecond = g_0000000141E10358;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pSecond = g_0000000141E10358;
    }
    void* pSecondName = VerifyAuthTokenRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000141286370* pThird = g_0000000141E10360;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pThird = g_0000000141E10360;
    }
    void* pThirdName = GenerateAuthTokenRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
    Deletable_0000000141286370* pFourth = g_0000000141E10348;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fauthentication_service_2eproto();
        pFourth = g_0000000141E10348;
    }
    void* pFourthName = GenerateAuthTokenResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pFourthName, reinterpret_cast<Owned_140718EE0*>(pFourth));
}
