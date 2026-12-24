// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000141112BA0
{
    virtual ~Deletable_0000000141112BA0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141112BA0* Variant_default_instance_;   // 0x0000000141D20760
extern Deletable_0000000141112BA0* Attribute_default_instance_;   // 0x0000000141D20768
extern Deletable_0000000141112BA0* g_0000000141D20758;   // 0x0000000141D20758
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Variant_descriptor_;   // 0x0000000141E772F0
extern const ::google::protobuf::Descriptor* Attribute_descriptor_;   // 0x0000000141E772E8
extern const ::google::protobuf::Descriptor* AttributeFilter_descriptor_;   // 0x0000000141E772C0

void sub_0000000141112A60(void* p1, void* p2);   // 0x0000000141112A60
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141112C40
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000141112AF0
void* sub_0000000141112AF0(void* p1, void* p2)
{
    sub_0000000141112A60(p1, p2);
    Deletable_0000000141112BA0* pFirst = Variant_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pFirst = Variant_default_instance_;
    }
    void* pFirstName = (void*)Variant_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141112BA0* pSecond = Attribute_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pSecond = Attribute_default_instance_;
    }
    void* pSecondName = (void*)Attribute_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_0000000141112BA0* pThird = g_0000000141D20758;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pThird = g_0000000141D20758;
    }
    void* pThirdName = (void*)AttributeFilter_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}
