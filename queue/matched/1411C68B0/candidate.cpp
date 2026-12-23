// Registers three generated messages' default instances by name, building them on first use.

struct Default_1411ACBE0
{
    virtual ~Default_1411ACBE0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Default_1411ACBE0* g_0000000141E0FB90;   // 0x0000000141E0FB90
extern Default_1411ACBE0* Attribute_default_instance_;   // 0x0000000141E0FB88
extern Default_1411ACBE0* g_0000000141E0FB98;   // 0x0000000141E0FB98
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Variant_descriptor_;   // 0x0000000141F669B8
extern const ::google::protobuf::Descriptor* Attribute_descriptor_;   // 0x0000000141F669B0
extern const ::google::protobuf::Descriptor* AttributeFilter_descriptor_;   // 0x0000000141F66980

void sub_00000001411C6820(void* p1, void* p2);   // 0x00000001411C6820
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();   // 0x00000001411C6A30
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411C68B0
void* sub_00000001411C68B0(void* p1, void* p2)
{
    sub_00000001411C6820(p1, p2);
    Default_1411ACBE0* pFirst = g_0000000141E0FB90;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pFirst = g_0000000141E0FB90;
    }
    void* pFirstName = (void*)Variant_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Default_1411ACBE0* pSecond = Attribute_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pSecond = Attribute_default_instance_;
    }
    void* pSecondName = (void*)Attribute_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Default_1411ACBE0* pThird = g_0000000141E0FB98;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fattribute_types_2eproto();
        pThird = g_0000000141E0FB98;
    }
    void* pThirdName = (void*)AttributeFilter_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
