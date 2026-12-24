// 0x00000001406EDB40  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406EDBC0
{
    virtual ~Deletable_00000001406EDBC0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406EDBC0* g_0000000141CEDCC8;   // 0x0000000141CEDCC8
extern Deletable_00000001406EDBC0* AttackerState_default_instance_;   // 0x0000000141CEDCD0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* UniqueBonusState_descriptor_;   // 0x0000000141E09428
extern const ::google::protobuf::Descriptor* AttackerState_descriptor_;   // 0x0000000141E09410

void sub_00000001406EDAB0(void* p1, void* p2);   // 0x00000001406EDAB0
void protobuf_AddDesc_common_attacker_state_2eproto();   // 0x00000001406EDC30
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406EDB40
void* sub_00000001406EDB40(void* p1, void* p2)
{
    sub_00000001406EDAB0(p1, p2);
    Deletable_00000001406EDBC0* pFirst = g_0000000141CEDCC8;
    if (!pFirst)
    {
        protobuf_AddDesc_common_attacker_state_2eproto();
        pFirst = g_0000000141CEDCC8;
    }
    void* pFirstName = (void*)UniqueBonusState_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406EDBC0* pSecond = AttackerState_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_common_attacker_state_2eproto();
        pSecond = AttackerState_default_instance_;
    }
    void* pSecondName = (void*)AttackerState_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
