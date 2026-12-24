// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_000000014113EB20
{
    virtual ~Deletable_000000014113EB20();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014113EB20* g_0000000141D20930;   // 0x0000000141D20930
extern Deletable_000000014113EB20* g_0000000141D20948;   // 0x0000000141D20948
extern Deletable_000000014113EB20* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141D20940
extern Deletable_000000014113EB20* g_0000000141D20938;   // 0x0000000141D20938
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ProcessTaskRequest_descriptor_;   // 0x0000000141E776A8
extern const ::google::protobuf::Descriptor* ProcessTaskResponse_descriptor_;   // 0x0000000141E776A0
extern const ::google::protobuf::Descriptor* GetAllValuesForAttributeRequest_descriptor_;   // 0x0000000141E776D8
extern const ::google::protobuf::Descriptor* GetAllValuesForAttributeResponse_descriptor_;   // 0x0000000141E776D0

void sub_000000014113E9A0(void* p1, void* p2);   // 0x000000014113E9A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();   // 0x000000014113EBE0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014113EA30
void* sub_000000014113EA30(void* p1, void* p2)
{
    sub_000000014113E9A0(p1, p2);
    Deletable_000000014113EB20* pFirst = g_0000000141D20930;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pFirst = g_0000000141D20930;
    }
    void* pFirstName = (void*)ProcessTaskRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014113EB20* pSecond = g_0000000141D20948;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pSecond = g_0000000141D20948;
    }
    void* pSecondName = (void*)ProcessTaskResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_000000014113EB20* pThird = GetAllValuesForAttributeRequest_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pThird = GetAllValuesForAttributeRequest_default_instance_;
    }
    void* pThirdName = (void*)GetAllValuesForAttributeRequest_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
    Deletable_000000014113EB20* pFourth = g_0000000141D20938;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_utilities_service_2eproto();
        pFourth = g_0000000141D20938;
    }
    void* pFourthName = (void*)GetAllValuesForAttributeResponse_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pFourthName, reinterpret_cast<Owned_1406A91E0*>(pFourth));
}
