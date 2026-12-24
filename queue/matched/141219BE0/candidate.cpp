struct Node_14119BC60
{
    void* p0;
    void* p8;
};

struct Unknown_1406DCD20;
int Size(Unknown_1406DCD20** ppUnknown);   // 0x00000001409F32A0

struct Metadata_14119BC60
{
    Node_14119BC60* pNode;
};

struct SubA_141219BE0;
struct SubB_141219BE0;
struct SubC_141219BE0;
int MessageSize_1406A88E0(const SubA_141219BE0* pSub);   // 0x00000001406A88E0
int MessageSize_141109CA0(void* pSub);   // 0x0000000141109CA0
int sub_00000001411281E0(const SubC_141219BE0* pSub);   // 0x00000001411281E0

struct IMessage14129E920;
struct Message14129E920
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage14129E920* pFirst;
    IMessage14129E920* pSecond;
    IMessage14129E920* pThird;
};
extern Message14129E920* SubscriberId_default_instance_;   // 0x0000000141D21200

struct Message_141219BE0
{
    void* pVtbl;
    Metadata_14119BC60 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubA_141219BE0* pA;                     // 0x18
    SubB_141219BE0* pB;                     // 0x20
    SubC_141219BE0* pC;                     // 0x28

    bool has_a() const { return aHasBits[0] & 1; }
    bool has_b() const { return static_cast<unsigned char>(aHasBits[0] >> 1) & 1; }
    bool has_c() const { return static_cast<unsigned char>(aHasBits[0] >> 2) & 1; }
    const SubA_141219BE0& a(const Message14129E920* pDefault) const { return pA ? *pA : *reinterpret_cast<SubA_141219BE0*>(pDefault->pFirst); }
    const SubB_141219BE0& b(const Message14129E920* pDefault) const { return pB ? *pB : *reinterpret_cast<SubB_141219BE0*>(pDefault->pSecond); }
    const SubC_141219BE0& c(const Message14129E920* pDefault) const { return pC ? *pC : *reinterpret_cast<SubC_141219BE0*>(pDefault->pThird); }
    int ByteSize();
};

// Lite message size: one tag byte plus the framed size of each of the three sub-messages present, then any unknown
// fields; caches the total.
// 0x0000000141219BE0
int Message_141219BE0::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        const Message14129E920* pDefault = SubscriberId_default_instance_;
        if (has_a())
            nTotal += 1 + MessageSize_1406A88E0(&a(pDefault));
        if (has_b())
            nTotal += 1 + MessageSize_141109CA0(const_cast<SubB_141219BE0*>(&b(pDefault)));
        if (has_c())
            nTotal += 1 + sub_00000001411281E0(&c(pDefault));
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_1406DCD20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
