struct Node_1412204D0
{
    void* p0;
    void* p8;
};

struct Unknown_14074CA20;
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Metadata_1412204D0
{
    Node_1412204D0* pNode;
};

struct SubA_14129E730;
struct SubB_14129E730;
struct SubC_14129E730;
int MessageSize_14118E530(const SubA_14129E730* pSub);   // 0x000000014118E530
int MessageSize_14118E1C0(void* pSub);   // 0x000000014118E1C0
int sub_00000001411AC8A0(const SubC_14129E730* pSub);   // 0x00000001411AC8A0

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
extern Message14129E920* SubscriberId_default_instance_;   // 0x0000000141E10448

struct Message_14129E730
{
    void* pVtbl;
    Metadata_1412204D0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubA_14129E730* pA;                     // 0x18
    SubB_14129E730* pB;                     // 0x20
    SubC_14129E730* pC;                     // 0x28

    bool has_a() const { return aHasBits[0] & 1; }
    bool has_b() const { return static_cast<unsigned char>(aHasBits[0] >> 1) & 1; }
    bool has_c() const { return static_cast<unsigned char>(aHasBits[0] >> 2) & 1; }
    const SubA_14129E730& a(const Message14129E920* pDefault) const { return pA ? *pA : *reinterpret_cast<SubA_14129E730*>(pDefault->pFirst); }
    const SubB_14129E730& b(const Message14129E920* pDefault) const { return pB ? *pB : *reinterpret_cast<SubB_14129E730*>(pDefault->pSecond); }
    const SubC_14129E730& c(const Message14129E920* pDefault) const { return pC ? *pC : *reinterpret_cast<SubC_14129E730*>(pDefault->pThird); }
    int ByteSize();
};

// Lite message size: one tag byte plus the framed size of each of the three sub-messages present, then any unknown
// fields; caches the total.
// 0x000000014129E730
int Message_14129E730::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        const Message14129E920* pDefault = SubscriberId_default_instance_;
        if (has_a())
            nTotal += 1 + MessageSize_14118E530(&a(pDefault));
        if (has_b())
            nTotal += 1 + MessageSize_14118E1C0(const_cast<SubB_14129E730*>(&b(pDefault)));
        if (has_c())
            nTotal += 1 + sub_00000001411AC8A0(&c(pDefault));
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_14074CA20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
