struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Owned_140720050
{
    virtual ~Owned_140720050();
};

extern Owned_140720050* BGSUtilQueryAttempt_default_instance_;   // 0x0000000141DDCD58
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSUtilQueryAttempt_descriptor_;   // 0x0000000141EF8250

void sub_000000014071FF70(void* p1, void* p2);   // 0x000000014071FF70
void protobuf_AddDesc_network_bgs_util_query_attempt_2eproto();   // 0x0000000140720090
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140720000
void* sub_0000000140720000(void* p1, void* p2)
{
    sub_000000014071FF70(p1, p2);
    Owned_140720050* pDescriptor = BGSUtilQueryAttempt_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_network_bgs_util_query_attempt_2eproto();
        pDescriptor = BGSUtilQueryAttempt_default_instance_;
    }
    void* pName = (void*)BGSUtilQueryAttempt_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pDescriptor);
}
