// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000141197260
{
    virtual ~Deletable_0000000141197260();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141197260* Variant_default_instance_;   // 0x0000000141E0F990
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141197260* Attribute_default_instance_;   // 0x0000000141E0F988
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141197260* g_0000000141E0F980;   // 0x0000000141E0F980
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Variant_descriptor_;   // 0x0000000141F66560
extern void* Attribute_descriptor_;   // 0x0000000141F66558
extern void* AttributeFilter_descriptor_;   // 0x0000000141F66530

void sub_0000000141197120(void* p1, void* p2);   // 0x0000000141197120
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141197300
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411971B0
void* sub_00000001411971B0(void* p1, void* p2)
{
    sub_0000000141197120(p1, p2);
    Deletable_0000000141197260* pFirst = Variant_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pFirst = Variant_default_instance_;
    }
    void* pFirstName = Variant_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141197260* pSecond = Attribute_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pSecond = Attribute_default_instance_;
    }
    void* pSecondName = Attribute_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000141197260* pThird = g_0000000141E0F980;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();
        pThird = g_0000000141E0F980;
    }
    void* pThirdName = AttributeFilter_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}
