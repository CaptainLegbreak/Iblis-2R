// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E104B0;   // 0x0000000141E104B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E104A8;   // 0x0000000141E104A8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E104B8;   // 0x0000000141E104B8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E104A0;   // 0x0000000141E104A0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* EmbedImage_descriptor_;   // 0x0000000141F67D18
extern void* Provider_descriptor_;   // 0x0000000141F67D30
extern void* EmbedHTML_descriptor_;   // 0x0000000141F67D58
extern void* EmbedInfo_descriptor_;   // 0x0000000141F67D20

void sub_00000001412A8480(void* p1, void* p2);   // 0x00000001412A8480
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();   // 0x00000001412A86C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412A8510
void* sub_00000001412A8510(void* p1, void* p2)
{
    sub_00000001412A8480(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E104B0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pFirst = g_0000000141E104B0;
    }
    void* pFirstName = EmbedImage_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E104A8;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pSecond = g_0000000141E104A8;
    }
    void* pSecondName = Provider_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E104B8;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pThird = g_0000000141E104B8;
    }
    void* pThirdName = EmbedHTML_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
    Deletable_0000000140714120* pFourth = g_0000000141E104A0;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fembed_types_2eproto();
        pFourth = g_0000000141E104A0;
    }
    void* pFourthName = EmbedInfo_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pFourthName, reinterpret_cast<Owned_140718EE0*>(pFourth));
}
