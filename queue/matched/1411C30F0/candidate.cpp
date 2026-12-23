// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_00000001411C31E0
{
    virtual ~Deletable_00000001411C31E0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001411C31E0* g_0000000141E0FB68;   // 0x0000000141E0FB68
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411C31E0* g_0000000141E0FB60;   // 0x0000000141E0FB60
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411C31E0* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141E0FB58
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001411C31E0* g_0000000141E0FB70;   // 0x0000000141E0FB70
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ProcessTaskRequest_descriptor_;   // 0x0000000141F66918
extern void* ProcessTaskResponse_descriptor_;   // 0x0000000141F66910
extern void* GetAllValuesForAttributeRequest_descriptor_;   // 0x0000000141F66948
extern void* GetAllValuesForAttributeResponse_descriptor_;   // 0x0000000141F66940

void sub_00000001411C3060(void* p1, void* p2);   // 0x00000001411C3060
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();   // 0x00000001411C32A0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411C30F0
void* sub_00000001411C30F0(void* p1, void* p2)
{
    sub_00000001411C3060(p1, p2);
    Deletable_00000001411C31E0* pFirst = g_0000000141E0FB68;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pFirst = g_0000000141E0FB68;
    }
    void* pFirstName = ProcessTaskRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001411C31E0* pSecond = g_0000000141E0FB60;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pSecond = g_0000000141E0FB60;
    }
    void* pSecondName = ProcessTaskResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_00000001411C31E0* pThird = GetAllValuesForAttributeRequest_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pThird = GetAllValuesForAttributeRequest_default_instance_;
    }
    void* pThirdName = GetAllValuesForAttributeRequest_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
    Deletable_00000001411C31E0* pFourth = g_0000000141E0FB70;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pFourth = g_0000000141E0FB70;
    }
    void* pFourthName = GetAllValuesForAttributeResponse_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pFourthName, reinterpret_cast<Owned_140718EE0*>(pFourth));
}
