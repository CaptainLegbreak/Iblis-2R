// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E0FFD8;   // 0x0000000141E0FFD8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FFD0;   // 0x0000000141E0FFD0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FFC0;   // 0x0000000141E0FFC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FFC8;   // 0x0000000141E0FFC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FFB8;   // 0x0000000141E0FFB8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* BlockedPlayer_descriptor_;   // 0x0000000141F67270
extern void* BlockPlayerOptions_descriptor_;   // 0x0000000141F67278
extern void* UnblockPlayerOptions_descriptor_;   // 0x0000000141F67288
extern void* UnblockPlayerAssignment_descriptor_;   // 0x0000000141F672A0
extern void* BlockListState_descriptor_;   // 0x0000000141F672B0

void sub_0000000141228F10(void* p1, void* p2);   // 0x0000000141228F10
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto();   // 0x00000001412291B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141228FA0
void* sub_0000000141228FA0(void* pArg1, void* pArg2)
{
    sub_0000000141228F10(pArg1, pArg2);
    Deletable_0000000140714120* p1 = g_0000000141E0FFD8;
    if (!p1) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p1 = g_0000000141E0FFD8; }
    void* pN1 = BlockedPlayer_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_0000000140714120* p2 = g_0000000141E0FFD0;
    if (!p2) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p2 = g_0000000141E0FFD0; }
    void* pN2 = BlockPlayerOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_0000000140714120* p3 = g_0000000141E0FFC0;
    if (!p3) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p3 = g_0000000141E0FFC0; }
    void* pN3 = UnblockPlayerOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_0000000140714120* p4 = g_0000000141E0FFC8;
    if (!p4) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p4 = g_0000000141E0FFC8; }
    void* pN4 = UnblockPlayerAssignment_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_0000000140714120* p5 = g_0000000141E0FFB8;
    if (!p5) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_types_2eproto(); p5 = g_0000000141E0FFB8; }
    void* pN5 = BlockListState_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
}
