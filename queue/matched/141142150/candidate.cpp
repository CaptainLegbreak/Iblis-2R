// Registers three generated messages' default instances by name, building them on first use.

struct Default_141128520
{
    virtual ~Default_141128520();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Default_141128520* g_0000000141D20968;   // 0x0000000141D20968
extern Default_141128520* Attribute_default_instance_;   // 0x0000000141D20960
extern Default_141128520* g_0000000141D20970;   // 0x0000000141D20970
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Variant_descriptor_;   // 0x0000000141E77748
extern const ::google::protobuf::Descriptor* Attribute_descriptor_;   // 0x0000000141E77740
extern const ::google::protobuf::Descriptor* AttributeFilter_descriptor_;   // 0x0000000141E77710

void sub_00000001411420C0(void* p1, void* p2);   // 0x00000001411420C0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411422D0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141142150
void* sub_0000000141142150(void* p1, void* p2)
{
    sub_00000001411420C0(p1, p2);
    Default_141128520* pFirst = g_0000000141D20968;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pFirst = g_0000000141D20968;
    }
    void* pFirstName = (void*)Variant_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Default_141128520* pSecond = Attribute_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pSecond = Attribute_default_instance_;
    }
    void* pSecondName = (void*)Attribute_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Default_141128520* pThird = g_0000000141D20970;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pThird = g_0000000141D20970;
    }
    void* pThirdName = (void*)AttributeFilter_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
