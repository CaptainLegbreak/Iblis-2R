// 0x00000001411D1E10  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001411D1E90
{
    virtual ~Deletable_00000001411D1E90();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001411D1E90* g_0000000141D20F40;   // 0x0000000141D20F40
extern Deletable_00000001411D1E90* g_0000000141D20F38;   // 0x0000000141D20F38
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GetEventOptions_descriptor_;   // 0x0000000141E783A0
extern const ::google::protobuf::Descriptor* ViewMarker_descriptor_;   // 0x0000000141E78398

void sub_00000001411D1D80(void* p1, void* p2);   // 0x00000001411D1D80
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();   // 0x00000001411D1F00
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001411D1E10
void* sub_00000001411D1E10(void* p1, void* p2)
{
    sub_00000001411D1D80(p1, p2);
    Deletable_00000001411D1E90* pFirst = g_0000000141D20F40;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
        pFirst = g_0000000141D20F40;
    }
    void* pFirstName = (void*)GetEventOptions_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001411D1E90* pSecond = g_0000000141D20F38;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();
        pSecond = g_0000000141D20F38;
    }
    void* pSecondName = (void*)ViewMarker_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
