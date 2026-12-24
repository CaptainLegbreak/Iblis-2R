// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000141223AB0
{
    virtual ~Deletable_0000000141223AB0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000141223AB0* EmbedImage_default_instance_;   // 0x0000000141D21288
extern Deletable_0000000141223AB0* Provider_default_instance_;   // 0x0000000141D21278
extern Deletable_0000000141223AB0* EmbedHTML_default_instance_;   // 0x0000000141D21290
extern Deletable_0000000141223AB0* EmbedInfo_default_instance_;   // 0x0000000141D21280
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* EmbedImage_descriptor_;   // 0x0000000141E78AA8
extern const ::google::protobuf::Descriptor* Provider_descriptor_;   // 0x0000000141E78AC0
extern const ::google::protobuf::Descriptor* EmbedHTML_descriptor_;   // 0x0000000141E78AE8
extern const ::google::protobuf::Descriptor* EmbedInfo_descriptor_;   // 0x0000000141E78AB0

void sub_0000000141223930(void* p1, void* p2);   // 0x0000000141223930
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();   // 0x0000000141223B70
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001412239C0
void* sub_00000001412239C0(void* p1, void* p2)
{
    sub_0000000141223930(p1, p2);
    Deletable_0000000141223AB0* pFirst = EmbedImage_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pFirst = EmbedImage_default_instance_;
    }
    void* pFirstName = (void*)EmbedImage_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000141223AB0* pSecond = Provider_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pSecond = Provider_default_instance_;
    }
    void* pSecondName = (void*)Provider_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_0000000141223AB0* pThird = EmbedHTML_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pThird = EmbedHTML_default_instance_;
    }
    void* pThirdName = (void*)EmbedHTML_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
    Deletable_0000000141223AB0* pFourth = EmbedInfo_default_instance_;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pFourth = EmbedInfo_default_instance_;
    }
    void* pFourthName = (void*)EmbedInfo_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pFourthName, reinterpret_cast<Owned_1406A91E0*>(pFourth));
}
