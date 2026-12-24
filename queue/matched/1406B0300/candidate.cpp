struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Owned_1406B0350
{
    virtual ~Owned_1406B0350();
};

extern Owned_1406B0350* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141CEDB48
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSUtilQueryAttempt_descriptor_;   // 0x0000000141E08FE8

void sub_00000001406B0270(void* p1, void* p2);   // 0x00000001406B0270
void protobuf_AddDesc_network_bgs_util_query_attempt_2eproto();   // 0x00000001406B0390
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B0300
void* sub_00000001406B0300(void* p1, void* p2)
{
    sub_00000001406B0270(p1, p2);
    Owned_1406B0350* pDescriptor = BGSUtilQueryAttempt_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_bgs_util_query_attempt_2eproto();
        pDescriptor = BGSUtilQueryAttempt_default_instance_;
    }
    void* pName = (void*)BGSUtilQueryAttempt_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pDescriptor);
}
